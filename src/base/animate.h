// https://github.com/felix-u 2026-12-29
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

enum { ANIMATE_FLOATS_MAX = 4 };

typedef struct {
    unsigned long long id;
    animate_Curve curve;
    int float_count;
    float targets[ANIMATE_FLOATS_MAX];
    float values[ANIMATE_FLOATS_MAX];
    float velocities[ANIMATE_FLOATS_MAX];
} animate_Animation;

typedef struct {
    animate_Animation animations[ANIMATE_MAX_ACTIVE];
    int animation_count;
} animate_State;

ANIMATE_FUNCTION animate_Animation *animate_find(animate_State *state, unsigned long long id);
ANIMATE_FUNCTION float animate_get(animate_State *state, unsigned long long id, float target);
ANIMATE_FUNCTION void  animate_get_floats(animate_State *state, unsigned long long id, int float_count, const float *targets, float *values);
ANIMATE_FUNCTION float animate_phase_advance(float phase, float delta_time_seconds, float period_seconds);
ANIMATE_FUNCTION float animate_pulse(float phase);
ANIMATE_FUNCTION void  animate_start(animate_State *state, unsigned long long id, float from, float to, animate_Curve curve);
ANIMATE_FUNCTION void  animate_start_floats(animate_State *state, unsigned long long id, int float_count, const float *from, const float *to, animate_Curve curve);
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
    animate_get_floats(state, id, 1, &target, &value);
    return value;
}

ANIMATE_FUNCTION void animate_get_floats(animate_State *state, unsigned long long id, int float_count, const float *targets, float *values) {
    animate_Animation *animation = animate_find(state, id);
    ANIMATE_ASSERT(animation == 0 || animation->float_count == float_count);
    for (int i = 0; i < float_count; i += 1) {
        if (animation != 0) animation->targets[i] = targets[i];
        values[i] = animation != 0 ? animation->values[i] : targets[i];
    }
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
    animate_start_floats(state, id, 1, &from, &to, curve);
}

ANIMATE_FUNCTION void animate_start_floats(animate_State *state, unsigned long long id, int float_count, const float *from, const float *to, animate_Curve curve) {
    ANIMATE_ASSERT(0 < float_count && float_count <= ANIMATE_FLOATS_MAX);
    animate_Animation *animation = animate_find(state, id);
    _Bool has_room = state->animation_count < ANIMATE_MAX_ACTIVE;
    if (animation == 0 && has_room) {
        animation = &state->animations[state->animation_count];
        state->animation_count += 1;
        *animation = (animate_Animation){ .id = id, .float_count = float_count };
        for (int i = 0; i < float_count; i += 1) animation->values[i] = from[i];
    }
    if (animation != 0) {
        ANIMATE_ASSERT(animation->float_count == float_count);
        animation->curve = curve;
        for (int i = 0; i < float_count; i += 1) animation->targets[i] = to[i];
    }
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
        float displacement_from_displacement = 0;
        float displacement_from_velocity = 0;
        float velocity_from_displacement = 0;
        float velocity_from_velocity = 0;
        float response_seconds = 0;

        switch (curve.kind) {
            case animate_Kind_LERP: {
                ANIMATE_ASSERT(curve.lerp_rate > 0);
                displacement_from_displacement = ANIMATE_EXPF(-curve.lerp_rate * t);
                velocity_from_displacement = -curve.lerp_rate * displacement_from_displacement;
                response_seconds = 1.f / curve.lerp_rate;
            } break;
            case animate_Kind_SPRING: {
                ANIMATE_ASSERT(curve.spring_duration_seconds > 0);
                ANIMATE_ASSERT(-1.f < curve.spring_bounce && curve.spring_bounce < 1.f);
                float natural_frequency = 2.f * ANIMATE__PI / curve.spring_duration_seconds;
                response_seconds = 1.f / natural_frequency;

                float damping_ratio = curve.spring_bounce >= 0 ? 1.f - curve.spring_bounce : 1.f / (1.f + curve.spring_bounce);
                float decay_rate = damping_ratio * natural_frequency;
                float critical_damping_tolerance = 1e-4f;
                _Bool is_underdamped = damping_ratio < 1.f - critical_damping_tolerance;
                if (is_underdamped) {
                    float decay = ANIMATE_EXPF(-decay_rate * t);
                    float damped_frequency = natural_frequency * ANIMATE_SQRTF(1.f - damping_ratio * damping_ratio);
                    float cosine = decay * ANIMATE_COSF(damped_frequency * t);
                    float sine = decay * ANIMATE_SINF(damped_frequency * t) / damped_frequency;
                    displacement_from_displacement = cosine + decay_rate * sine;
                    displacement_from_velocity = sine;
                    velocity_from_displacement = -natural_frequency * natural_frequency * sine;
                    velocity_from_velocity = cosine - decay_rate * sine;
                }
                _Bool is_overdamped = damping_ratio > 1.f + critical_damping_tolerance;
                _Bool is_critically_damped = !is_underdamped && !is_overdamped;
                if (is_critically_damped) {
                    float decay = ANIMATE_EXPF(-natural_frequency * t);
                    displacement_from_displacement = decay * (1.f + natural_frequency * t);
                    displacement_from_velocity = decay * t;
                    velocity_from_displacement = -decay * natural_frequency * natural_frequency * t;
                    velocity_from_velocity = decay * (1.f - natural_frequency * t);
                }
                if (is_overdamped) {
                    float spread = natural_frequency * ANIMATE_SQRTF(damping_ratio * damping_ratio - 1.f);
                    float slow_rate = spread - decay_rate;
                    float slow_decay = ANIMATE_EXPF(slow_rate * t);
                    float fast_rate = -spread - decay_rate;
                    float fast_decay = ANIMATE_EXPF(fast_rate * t);
                    float rate_difference = fast_rate - slow_rate;
                    displacement_from_displacement = (fast_rate * slow_decay - slow_rate * fast_decay) / rate_difference;
                    displacement_from_velocity = (fast_decay - slow_decay) / rate_difference;
                    velocity_from_displacement = slow_rate * fast_rate * (slow_decay - fast_decay) / rate_difference;
                    velocity_from_velocity = (fast_rate * fast_decay - slow_rate * slow_decay) / rate_difference;
                }
            } break;
            default: ANIMATE_ASSERT(0 && "unreachable"); break;
        }

        _Bool is_settled = 1;
        int float_count = animation->float_count;
        for (int j = 0; j < float_count; j += 1) {
            float displacement = animation->values[j] - animation->targets[j];
            float velocity = animation->velocities[j];
            float next_displacement = displacement_from_displacement * displacement + displacement_from_velocity * velocity;
            animation->values[j] = animation->targets[j] + next_displacement;
            float next_velocity = velocity_from_displacement * displacement + velocity_from_velocity * velocity;
            animation->velocities[j] = next_velocity;

            float distance = next_displacement < 0 ? -next_displacement : next_displacement;
            is_settled = is_settled && (distance <= curve.settle_distance);
            float speed = next_velocity < 0 ? -next_velocity : next_velocity;
            is_settled = is_settled && (speed * response_seconds <= curve.settle_distance);
        }
        if (is_settled) {
            state->animation_count -= 1;
            *animation = state->animations[state->animation_count];
        }
    }
}


#endif // ANIMATE_IMPLEMENTATION
