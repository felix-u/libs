// https://github.com/felix-u 2026-12-23
// Public domain. NO WARRANTY - use at your own risk.

#if !defined(ANIMATE_H)
#define ANIMATE_H


#if !defined(ANIMATE_FUNCTION)
    #define ANIMATE_FUNCTION
#endif

#if !defined(ANIMATE_MAX_ACTIVE)
    #define ANIMATE_MAX_ACTIVE 32
#endif

typedef enum {
    animate_Kind_SPRING = 0,
    animate_Kind_LERP,
} animate_Kind;

typedef struct {
    animate_Kind kind;
    float lerp_rate;
    float settle_distance;
    float spring_bounce;
    float spring_duration_seconds;
} animate_Curve;

// TODO(felix): Investigate how much caller code animating vectors and colours would go away if an animation held up to 4 floats.
typedef struct {
    unsigned long long id;
    animate_Curve curve;
    float target;
    float value;
    float velocity;
} animate_Animation;

typedef struct {
    animate_Animation animations[ANIMATE_MAX_ACTIVE];
    int animation_count;
} animate_State;

ANIMATE_FUNCTION animate_Animation *animate_find(animate_State *state, unsigned long long id);
ANIMATE_FUNCTION float animate_get(animate_State *state, unsigned long long id, float target);
ANIMATE_FUNCTION float animate_phase_advance(float phase, float delta_time_seconds, float period_seconds);
ANIMATE_FUNCTION float animate_pulse(float phase);
ANIMATE_FUNCTION void  animate_start(animate_State *state, unsigned long long id, float from, float to, animate_Curve curve);
ANIMATE_FUNCTION void  animate_stop(animate_State *state, unsigned long long id);
ANIMATE_FUNCTION void  animate_update_all(animate_State *state, float delta_time_seconds);


#endif // ANIMATE_H


#if defined(ANIMATE_IMPLEMENTATION)


#if !defined(ANIMATE_ASSERT)
    #include <assert.h>
    #define ANIMATE_ASSERT assert
#endif

#if !defined(ANIMATE_EXPF)
    #include <math.h>
    #define ANIMATE_EXPF expf
    #define ANIMATE_COSF cosf
    #define ANIMATE_SINF sinf
    #define ANIMATE_SQRTF sqrtf
#endif

#define ANIMATE__PI 3.14159265358979f

ANIMATE_FUNCTION animate_Animation *animate_find(animate_State *state, unsigned long long id) {
    animate_Animation *found = 0;
    for (int i = 0; i < state->animation_count && found == 0; i += 1) {
        if (state->animations[i].id == id) found = &state->animations[i];
    }
    return found;
}

ANIMATE_FUNCTION float animate_get(animate_State *state, unsigned long long id, float target) {
    float value = target;
    animate_Animation *animation = animate_find(state, id);
    if (animation != 0) {
        animation->target = target;
        value = animation->value;
    }
    return value;
}

ANIMATE_FUNCTION float animate_phase_advance(float phase, float delta_time_seconds, float period_seconds) {
    ANIMATE_ASSERT(period_seconds > 0);
    float advanced = phase + delta_time_seconds / period_seconds;
    float next_phase = advanced - (float)(long long)advanced;
    if (next_phase < 0) next_phase += 1.f;
    return next_phase;
}

ANIMATE_FUNCTION float animate_pulse(float phase) {
    float pulse = 0.5f - 0.5f * ANIMATE_COSF(2.f * ANIMATE__PI * phase);
    return pulse;
}

ANIMATE_FUNCTION void animate_start(animate_State *state, unsigned long long id, float from, float to, animate_Curve curve) {
    animate_Animation *animation = animate_find(state, id);
    if (animation == 0) {
        ANIMATE_ASSERT(state->animation_count < ANIMATE_MAX_ACTIVE);
        animation = &state->animations[state->animation_count];
        state->animation_count += 1;
        *animation = (animate_Animation){ .id = id, .value = from };
    }
    animation->curve = curve;
    animation->target = to;
}

ANIMATE_FUNCTION void animate_stop(animate_State *state, unsigned long long id) {
    animate_Animation *animation = animate_find(state, id);
    if (animation != 0) {
        state->animation_count -= 1;
        *animation = state->animations[state->animation_count];
    }
}

ANIMATE_FUNCTION void animate_update_all(animate_State *state, float delta_time_seconds) {
    float t = delta_time_seconds;
    for (int i = state->animation_count - 1; i >= 0; i -= 1) {
        animate_Animation *animation = &state->animations[i];
        animate_Curve curve = animation->curve;
        float displacement = animation->value - animation->target;
        float velocity = animation->velocity;
        float next_displacement = 0;
        float next_velocity = 0;
        float response_seconds = 0;

        switch (curve.kind) {
            case animate_Kind_LERP: {
                ANIMATE_ASSERT(curve.lerp_rate > 0);
                next_displacement = displacement * ANIMATE_EXPF(-curve.lerp_rate * t);
                next_velocity = -curve.lerp_rate * next_displacement;
                response_seconds = 1.f / curve.lerp_rate;
            } break;
            case animate_Kind_SPRING: {
                ANIMATE_ASSERT(curve.spring_duration_seconds > 0);
                ANIMATE_ASSERT(-1.f < curve.spring_bounce && curve.spring_bounce < 1.f);
                float natural_frequency = 2.f * ANIMATE__PI / curve.spring_duration_seconds;
                float damping_ratio = curve.spring_bounce >= 0 ? 1.f - curve.spring_bounce : 1.f / (1.f + curve.spring_bounce);
                float decay_rate = damping_ratio * natural_frequency;
                response_seconds = 1.f / natural_frequency;

                float critical_damping_tolerance = 1e-4f;
                _Bool is_underdamped = damping_ratio < 1.f - critical_damping_tolerance;
                _Bool is_overdamped = damping_ratio > 1.f + critical_damping_tolerance;
                _Bool is_critically_damped = !is_underdamped && !is_overdamped;

                if (is_underdamped) {
                    float damped_frequency = natural_frequency * ANIMATE_SQRTF(1.f - damping_ratio * damping_ratio);
                    float decay = ANIMATE_EXPF(-decay_rate * t);
                    float cosine = ANIMATE_COSF(damped_frequency * t);
                    float sine = ANIMATE_SINF(damped_frequency * t);
                    float displacement_sine_amount = (velocity + decay_rate * displacement) / damped_frequency;
                    float velocity_sine_amount = (natural_frequency * natural_frequency * displacement + decay_rate * velocity) / damped_frequency;
                    next_displacement = decay * (displacement * cosine + displacement_sine_amount * sine);
                    next_velocity = decay * (velocity * cosine - velocity_sine_amount * sine);
                }
                if (is_critically_damped) {
                    float decay = ANIMATE_EXPF(-natural_frequency * t);
                    float slope = velocity + natural_frequency * displacement;
                    next_displacement = decay * (displacement + slope * t);
                    next_velocity = decay * (velocity - natural_frequency * slope * t);
                }
                if (is_overdamped) {
                    float spread = natural_frequency * ANIMATE_SQRTF(damping_ratio * damping_ratio - 1.f);
                    float slow_rate = spread - decay_rate;
                    float fast_rate = -spread - decay_rate;
                    float fast_amount = (velocity - slow_rate * displacement) / (fast_rate - slow_rate);
                    float slow_amount = displacement - fast_amount;
                    float slow_decay = ANIMATE_EXPF(slow_rate * t);
                    float fast_decay = ANIMATE_EXPF(fast_rate * t);
                    next_displacement = slow_amount * slow_decay + fast_amount * fast_decay;
                    next_velocity = slow_rate * slow_amount * slow_decay + fast_rate * fast_amount * fast_decay;
                }
            } break;
            default: ANIMATE_ASSERT(0 && "unknown animate_Kind"); break;
        }

        animation->value = animation->target + next_displacement;
        animation->velocity = next_velocity;

        float distance = next_displacement < 0 ? -next_displacement : next_displacement;
        float speed = next_velocity < 0 ? -next_velocity : next_velocity;
        _Bool is_settled = distance <= curve.settle_distance;
        is_settled = is_settled && (speed * response_seconds <= curve.settle_distance);
        if (is_settled) {
            state->animation_count -= 1;
            *animation = state->animations[state->animation_count];
        }
    }
}


#endif // ANIMATE_IMPLEMENTATION
