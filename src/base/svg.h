// https://github.com/felix-u 2026-12-28
// Public domain. NO WARRANTY - use at your own risk.

#if !defined(SVG_H)
#define SVG_H


#if !defined(SVG_FUNCTION)
    #define SVG_FUNCTION
#endif

#if !defined(SVG_MAX_DEPTH)
    #define SVG_MAX_DEPTH 32
#endif
#if !defined(SVG_MAX_DRAW_CROSSINGS)
    #define SVG_MAX_DRAW_CROSSINGS 1024
#endif
#if !defined(SVG_MAX_DRAW_WIDTH)
    #define SVG_MAX_DRAW_WIDTH 4096
#endif
#if !defined(SVG_MAX_GRADIENT_DEFINITIONS)
    #define SVG_MAX_GRADIENT_DEFINITIONS 128
#endif

typedef struct { const char *start, *end; } svg_String;

typedef struct { float x, y; } svg_Point;

typedef enum {
    svg_Error_OK = 0,
    svg_Error_OUT_OF_MEMORY,
    svg_Error_TOO_DEEP,
    svg_Error_UNBALANCED_ELEMENTS,
    svg_Error_SYNTAX,
} svg_Error;

typedef enum {
    svg_Paint_Kind_NONE = 0,
    svg_Paint_Kind_COLOR,
    svg_Paint_Kind_CURRENT_COLOR,
    svg_Paint_Kind_GRADIENT,
} svg_Paint_Kind;

typedef struct {
    svg_Paint_Kind kind;
    unsigned color;
    unsigned gradient;
} svg_Paint;

typedef struct {
    unsigned first_point;
    unsigned point_count;
    _Bool is_closed;
} svg_Contour;

typedef struct {
    unsigned first_contour;
    unsigned contour_count;
    svg_Paint fill;
    float fill_opacity;
} svg_Shape;

typedef struct {
    float offset;
    unsigned color;
} svg_Gradient_Stop;

typedef struct {
    float gradient_from_image[6];
    unsigned first_stop;
    unsigned stop_count;
} svg_Gradient;

typedef struct {
    float width;
    float height;
    svg_Shape *shapes;
    unsigned shape_count;
    svg_Contour *contours;
    unsigned contour_count;
    svg_Point *points;
    unsigned point_count;
    svg_Gradient *gradients;
    unsigned gradient_count;
    svg_Gradient_Stop *stops;
    unsigned stop_count;
    svg_Error error;
} svg_Image;

SVG_FUNCTION svg_Error svg_draw(svg_Image image, unsigned current_color, unsigned *pixels, int width, int height);
SVG_FUNCTION svg_Image svg_parse(const char *data, unsigned long long size, void *memory, unsigned long long memory_size);


#endif // SVG_H


#if defined(SVG_IMPLEMENTATION)


#if !defined(SVG_ASSERT)
    #include <assert.h>
    #define SVG_ASSERT assert
#endif

#if !defined(SVG_SINF)
    #include <math.h>
    #define SVG_SINF sinf
    #define SVG_COSF cosf
    #define SVG_SQRTF sqrtf
    #define SVG_ATAN2F atan2f
#endif

#define SVG__PI 3.14159265358979f

typedef struct {
    svg_Paint_Kind kind;
    unsigned color;
    svg_String gradient_id;
} svg__Paint_Source;

typedef enum {
    svg__Line_Cap_BUTT = 0,
    svg__Line_Cap_ROUND,
    svg__Line_Cap_SQUARE,
} svg__Line_Cap;

typedef enum {
    svg__Line_Join_MITER = 0,
    svg__Line_Join_BEVEL,
    svg__Line_Join_ROUND,
} svg__Line_Join;

typedef struct {
    float transform[6];
    svg__Paint_Source fill;
    float fill_opacity;
    svg__Paint_Source stroke;
    float stroke_opacity;
    float stroke_width;
    float stroke_miter_limit;
    svg__Line_Cap stroke_line_cap;
    svg__Line_Join stroke_line_join;
    unsigned gradient_definition_id;
} svg__State;

typedef struct {
    svg_String id;
    float x1, y1, x2, y2;
    unsigned first_stop;
    unsigned stop_count;
} svg__Gradient_Definition;

typedef struct {
    svg_Image image;
    unsigned contour_capacity;
    unsigned point_capacity;

    svg__State states[SVG_MAX_DEPTH];
    int depth;

    svg__Gradient_Definition gradient_definitions[SVG_MAX_GRADIENT_DEFINITIONS];
    unsigned gradient_definition_count;

    svg_Point current_point;
    svg_Point contour_start;
    _Bool has_open_contour;
    float shape_left, shape_top, shape_right, shape_bottom;
} svg__Parser;

static _Bool svg__equals(svg_String string, const char *literal) {
    const char *c = string.start;
    for (; c < string.end && *literal != 0 && *c == *literal; c += 1, literal += 1) {}
    return c == string.end && *literal == 0;
}

static float svg__absolute(float x) {
    return x < 0 ? -x : x;
}

static _Bool svg__is_whitespace(char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

static svg_String svg__trim(svg_String string) {
    while (string.start < string.end && svg__is_whitespace(string.start[0])) string.start += 1;
    while (string.start < string.end && svg__is_whitespace(string.end[-1])) string.end -= 1;
    return string;
}

static void svg__skip_separators(svg_String *string) {
    static const _Bool is_separator[256] = { [' '] = 1, ['\t'] = 1, ['\n'] = 1, ['\r'] = 1, [','] = 1 };
    while (string->start < string->end && is_separator[(unsigned char)string->start[0]]) string->start += 1;
}

static _Bool svg__is_digit(char c) {
    return '0' <= c && c <= '9';
}

static float svg__read_number(svg_String *string, _Bool *ok) {
    svg__skip_separators(string);
    double sign = 1.0;
    const char *c = string->start;
    char sign_character = c < string->end ? *c : 0;
    if (sign_character == '-' || sign_character == '+') {
        if (sign_character == '-') sign = -1.0;
        c += 1;
    }
    double value = 0;
    _Bool has_digits = 0;
    while (c < string->end && svg__is_digit(*c)) {
        value = value * 10.0 + (double)(*c - '0');
        has_digits = 1;
        c += 1;
    }
    if (c < string->end && *c == '.') {
        c += 1;
        double place = 0.1;
        while (c < string->end && svg__is_digit(*c)) {
            value += place * (double)(*c - '0');
            place *= 0.1;
            has_digits = 1;
            c += 1;
        }
    }
    *ok = has_digits;
    if (has_digits) string->start = c;
    return (float)(sign * value);
}

static float svg__read_single_number(svg_String string) {
    _Bool ok = 0;
    svg_String rest = svg__trim(string);
    float value = svg__read_number(&rest, &ok);
    _Bool is_plain_number = ok && rest.start == rest.end;
    if (!is_plain_number) SVG_ASSERT(0 && "TODO(felix)");
    return value;
}

static float svg__read_opacity(svg_String string) {
    float opacity = svg__read_single_number(string);
    return opacity < 0 ? 0 : opacity > 1 ? 1 : opacity;
}

static void svg__matrix_multiply(float result[6], const float a[6], const float b[6]) {
    float product[6] = {
        a[0] * b[0] + a[2] * b[1],
        a[1] * b[0] + a[3] * b[1],
        a[0] * b[2] + a[2] * b[3],
        a[1] * b[2] + a[3] * b[3],
        a[0] * b[4] + a[2] * b[5] + a[4],
        a[1] * b[4] + a[3] * b[5] + a[5],
    };
    for (int i = 0; i < 6; i += 1) result[i] = product[i];
}

static svg_Point svg__matrix_apply(const float m[6], svg_Point p) {
    svg_Point result = { m[0] * p.x + m[2] * p.y + m[4], m[1] * p.x + m[3] * p.y + m[5] };
    return result;
}

static unsigned svg__read_color(svg_String string) {
    string = svg__trim(string);
    unsigned color = 0x000000ff;
    _Bool is_six_digit_hex = string.end - string.start == 7 && string.start[0] == '#';
    if (is_six_digit_hex) {
        unsigned value = 0;
        for (int i = 1; i < 7; i += 1) {
            char c = string.start[i];
            unsigned digit = 0;
            if ('0' <= c && c <= '9') digit = (unsigned)(c - '0');
            else if ('a' <= c && c <= 'f') digit = (unsigned)(c - 'a' + 10);
            else if ('A' <= c && c <= 'F') digit = (unsigned)(c - 'A' + 10);
            else SVG_ASSERT(0 && "TODO(felix)");
            value = value << 4 | digit;
        }
        color = value << 8 | 0xff;
    } else SVG_ASSERT(0 && "TODO(felix)");
    return color;
}

static svg__Paint_Source svg__read_paint(svg_String string) {
    string = svg__trim(string);

    static const char url_start[] = "url(#";
    enum { URL_START_LENGTH = sizeof url_start - 1 };
    _Bool is_url = string.end - string.start >= URL_START_LENGTH;
    for (int i = 0; is_url && i < URL_START_LENGTH; i += 1) is_url = string.start[i] == url_start[i];

    svg__Paint_Source paint = {0};
    if (svg__equals(string, "currentColor")) {
        paint.kind = svg_Paint_Kind_CURRENT_COLOR;
    } else if (svg__equals(string, "none")) {
        paint.kind = svg_Paint_Kind_NONE;
    } else if (is_url) {
        svg_String id = { string.start + URL_START_LENGTH, string.start + URL_START_LENGTH };
        while (id.end < string.end && id.end[0] != ')') id.end += 1;
        if (id.end + 1 != string.end) SVG_ASSERT(0 && "TODO(felix)");
        paint = (svg__Paint_Source){ .kind = svg_Paint_Kind_GRADIENT, .gradient_id = id };
    } else paint = (svg__Paint_Source){ .kind = svg_Paint_Kind_COLOR, .color = svg__read_color(string) };
    return paint;
}

static _Bool svg__point_room(svg__Parser *svg, unsigned count) {
    _Bool has_room = svg->image.point_count + count <= svg->point_capacity;
    if (!has_room) svg->image.error = svg_Error_OUT_OF_MEMORY;
    return has_room;
}

static void svg__add_point(svg__Parser *svg, svg_Point point) {
    svg->image.points[svg->image.point_count] = point;
    svg->image.point_count += 1;
    if (point.x < svg->shape_left) svg->shape_left = point.x;
    if (point.y < svg->shape_top) svg->shape_top = point.y;
    if (point.x > svg->shape_right) svg->shape_right = point.x;
    if (point.y > svg->shape_bottom) svg->shape_bottom = point.y;
}

static void svg__move_to(svg__Parser *svg, svg_Point point) {
    _Bool has_room = svg->image.contour_count < svg->contour_capacity && svg__point_room(svg, 1);
    if (!has_room) svg->image.error = svg_Error_OUT_OF_MEMORY;
    if (has_room) {
        svg->image.contours[svg->image.contour_count] = (svg_Contour){ .first_point = svg->image.point_count };
        svg->image.contour_count += 1;
        svg__add_point(svg, point);
        svg->has_open_contour = 1;
    }
    svg->current_point = point;
    svg->contour_start = point;
}

static void svg__cubic_to(svg__Parser *svg, svg_Point control_1, svg_Point control_2, svg_Point end) {
    if (!svg->has_open_contour) svg__move_to(svg, svg->current_point);
    if (svg->has_open_contour && svg__point_room(svg, 3)) {
        svg__add_point(svg, control_1);
        svg__add_point(svg, control_2);
        svg__add_point(svg, end);
        svg->image.contours[svg->image.contour_count - 1].point_count = svg->image.point_count - svg->image.contours[svg->image.contour_count - 1].first_point;
    }
    svg->current_point = end;
}

static void svg__line_to(svg__Parser *svg, svg_Point end) {
    svg_Point start = svg->current_point;
    svg_Point control_1 = { start.x + (end.x - start.x) / 3.f, start.y + (end.y - start.y) / 3.f };
    svg_Point control_2 = { start.x + (end.x - start.x) * 2.f / 3.f, start.y + (end.y - start.y) * 2.f / 3.f };
    svg__cubic_to(svg, control_1, control_2, end);
}

static void svg__close(svg__Parser *svg) {
    if (svg->has_open_contour) {
        float dx = svg->current_point.x - svg->contour_start.x;
        float dy = svg->current_point.y - svg->contour_start.y;
        if (dx * dx + dy * dy > 1e-12f) svg__line_to(svg, svg->contour_start);
        svg->image.contours[svg->image.contour_count - 1].is_closed = 1;
    }
    svg->has_open_contour = 0;
    svg->current_point = svg->contour_start;
}

static void svg__arc_to(svg__Parser *svg, float radius_x, float radius_y, float rotation_degrees, _Bool large_arc, _Bool sweep, svg_Point end) {
    float rx = radius_x < 0 ? -radius_x : radius_x;
    float ry = radius_y < 0 ? -radius_y : radius_y;
    svg_Point start = svg->current_point;
    float dx_half = 0.5f * (start.x - end.x);
    float dy_half = 0.5f * (start.y - end.y);
    _Bool is_degenerate = rx < 1e-6f || ry < 1e-6f || (dx_half * dx_half + dy_half * dy_half) < 1e-12f;
    if (is_degenerate) svg__line_to(svg, end);
    else {
        float rotation = rotation_degrees * (SVG__PI / 180.f);
        float cosine = SVG_COSF(rotation);
        float sine = SVG_SINF(rotation);
        float x1 = cosine * dx_half + sine * dy_half;
        float y1 = -sine * dx_half + cosine * dy_half;

        float radii_scale = (x1 * x1) / (rx * rx) + (y1 * y1) / (ry * ry);
        if (radii_scale > 1) {
            float root = SVG_SQRTF(radii_scale);
            rx *= root;
            ry *= root;
        }
        float numerator = rx * rx * ry * ry - rx * rx * y1 * y1 - ry * ry * x1 * x1;
        float denominator = rx * rx * y1 * y1 + ry * ry * x1 * x1;
        float factor = denominator > 0 && numerator > 0 ? SVG_SQRTF(numerator / denominator) : 0;
        if (large_arc == sweep) factor = -factor;
        float centre_x1 = factor * rx * y1 / ry;
        float centre_y1 = -factor * ry * x1 / rx;

        float start_angle = SVG_ATAN2F((y1 - centre_y1) / ry, (x1 - centre_x1) / rx);
        float end_angle = SVG_ATAN2F((-y1 - centre_y1) / ry, (-x1 - centre_x1) / rx);
        float sweep_angle = end_angle - start_angle;
        if (sweep && sweep_angle < 0) sweep_angle += 2.f * SVG__PI;
        if (!sweep && sweep_angle > 0) sweep_angle -= 2.f * SVG__PI;

        float sweep_magnitude = sweep_angle < 0 ? -sweep_angle : sweep_angle;
        int segment_count = (int)(sweep_magnitude / (0.5f * SVG__PI) + 0.999f);
        if (segment_count < 1) segment_count = 1;
        float segment_angle = sweep_angle / (float)segment_count;
        float handle = 4.f / 3.f * SVG_SINF(0.25f * segment_angle) / SVG_COSF(0.25f * segment_angle);

        float angle = start_angle;
        float centre_x = cosine * centre_x1 - sine * centre_y1 + 0.5f * (start.x + end.x);
        float centre_y = sine * centre_x1 + cosine * centre_y1 + 0.5f * (start.y + end.y);
        for (int segment = 0; segment < segment_count; segment += 1) {
            float cos_a = SVG_COSF(angle);
            float sin_a = SVG_SINF(angle);
            svg_Point ellipse_a_tangent = { -rx * sin_a, ry * cos_a };
            svg_Point control_1_local = { rx * cos_a + handle * ellipse_a_tangent.x, ry * sin_a + handle * ellipse_a_tangent.y };
            svg_Point control_1 = { centre_x + cosine * control_1_local.x - sine * control_1_local.y, centre_y + sine * control_1_local.x + cosine * control_1_local.y };
            float next_angle = angle + segment_angle;
            float cos_b = SVG_COSF(next_angle);
            float sin_b = SVG_SINF(next_angle);
            svg_Point ellipse_b_tangent = { -rx * sin_b, ry * cos_b };
            svg_Point ellipse_b = { rx * cos_b, ry * sin_b };
            svg_Point control_2_local = { ellipse_b.x - handle * ellipse_b_tangent.x, ellipse_b.y - handle * ellipse_b_tangent.y };
            svg_Point control_2 = { centre_x + cosine * control_2_local.x - sine * control_2_local.y, centre_y + sine * control_2_local.x + cosine * control_2_local.y };
            svg_Point segment_end = segment + 1 == segment_count ? end : (svg_Point){ centre_x + cosine * ellipse_b.x - sine * ellipse_b.y, centre_y + sine * ellipse_b.x + cosine * ellipse_b.y };
            svg__cubic_to(svg, control_1, control_2, segment_end);
            angle = next_angle;
        }
    }
}

static _Bool svg__read_flag(svg_String *string, _Bool *ok) {
    svg__skip_separators(string);
    char flag_character = string->start < string->end ? string->start[0] : 0;
    *ok = flag_character == '0' || flag_character == '1';
    _Bool flag = 0;
    if (*ok) {
        flag = string->start[0] == '1';
        string->start += 1;
    }
    return flag;
}

static void svg__rectangle(svg__Parser *svg, float x, float y, float width, float height, float radius) {
    float corner_x = radius > 0.5f * width ? 0.5f * width : radius;
    float corner_y = radius > 0.5f * height ? 0.5f * height : radius;
    _Bool is_rounded = corner_x > 0 && corner_y > 0;
    if (!is_rounded) {
        svg__move_to(svg, (svg_Point){ x, y });
        svg__line_to(svg, (svg_Point){ x + width, y });
        svg__line_to(svg, (svg_Point){ x + width, y + height });
        svg__line_to(svg, (svg_Point){ x, y + height });
        svg__close(svg);
    } else {
        svg__move_to(svg, (svg_Point){ x + corner_x, y });
        float right = x + width;
        svg__line_to(svg, (svg_Point){ right - corner_x, y });
        float quarter_circle_handle_ratio = 0.5522847f;
        float kx = quarter_circle_handle_ratio * corner_x;
        float ky = quarter_circle_handle_ratio * corner_y;
        svg__cubic_to(svg, (svg_Point){ right - corner_x + kx, y }, (svg_Point){ right, y + corner_y - ky }, (svg_Point){ right, y + corner_y });
        float bottom = y + height;
        svg__line_to(svg, (svg_Point){ right, bottom - corner_y });
        svg__cubic_to(svg, (svg_Point){ right, bottom - corner_y + ky }, (svg_Point){ right - corner_x + kx, bottom }, (svg_Point){ right - corner_x, bottom });
        svg__line_to(svg, (svg_Point){ x + corner_x, bottom });
        svg__cubic_to(svg, (svg_Point){ x + corner_x - kx, bottom }, (svg_Point){ x, bottom - corner_y + ky }, (svg_Point){ x, bottom - corner_y });
        svg__line_to(svg, (svg_Point){ x, y + corner_y });
        svg__cubic_to(svg, (svg_Point){ x, y + corner_y - ky }, (svg_Point){ x + corner_x - kx, y }, (svg_Point){ x + corner_x, y });
        svg__close(svg);
    }
}

typedef struct {
    svg_Point position;
    svg_Point derivative;
} svg__Offset;

static svg__Offset svg__cubic_offset(const svg_Point p[4], float t, float distance) {
    float s = 1.f - t;
    float weights[4] = { s * s * s, 3.f * s * s * t, 3.f * s * t * t, t * t * t };
    svg_Point position = {0};
    for (int i = 0; i < 4; i += 1) {
        position.x += weights[i] * p[i].x;
        position.y += weights[i] * p[i].y;
    }
    float derivative_weights[3] = { 3.f * s * s, 6.f * s * t, 3.f * t * t };
    svg_Point derivative = {0};
    for (int i = 0; i < 3; i += 1) {
        derivative.x += derivative_weights[i] * (p[i + 1].x - p[i].x);
        derivative.y += derivative_weights[i] * (p[i + 1].y - p[i].y);
    }
    float second_derivative_weights[2] = { 6.f * s, 6.f * t };
    svg_Point second_derivative = {0};
    for (int i = 0; i < 2; i += 1) {
        second_derivative.x += second_derivative_weights[i] * (p[i + 2].x - 2.f * p[i + 1].x + p[i].x);
        second_derivative.y += second_derivative_weights[i] * (p[i + 2].y - 2.f * p[i + 1].y + p[i].y);
    }

    float control_length = 0;
    for (int i = 0; i < 3; i += 1) control_length += svg__absolute(p[i + 1].x - p[i].x) + svg__absolute(p[i + 1].y - p[i].y);
    float speed = SVG_SQRTF(derivative.x * derivative.x + derivative.y * derivative.y);
    _Bool has_speed = speed > 1e-3f * control_length;

    svg_Point direction = derivative;
    if (!has_speed) {
        float toward_middle = t < 0.5f ? 1.f : -1.f;
        direction = (svg_Point){ toward_middle * second_derivative.x, toward_middle * second_derivative.y };
    }
    float direction_length = SVG_SQRTF(direction.x * direction.x + direction.y * direction.y);
    if (direction_length <= 1e-3f * control_length) {
        direction = (svg_Point){ p[3].x - p[0].x, p[3].y - p[0].y };
        direction_length = SVG_SQRTF(direction.x * direction.x + direction.y * direction.y);
    }
    svg_Point tangent = { 1, 0 };
    if (direction_length > 0) tangent = (svg_Point){ direction.x / direction_length, direction.y / direction_length };

    float offset_speed = 0;
    if (has_speed) offset_speed = speed + distance * (derivative.x * second_derivative.y - derivative.y * second_derivative.x) / (speed * speed);
    return (svg__Offset){
        .position = { position.x + distance * tangent.y, position.y - distance * tangent.x },
        .derivative = { offset_speed * tangent.x, offset_speed * tangent.y },
    };
}

static svg_Point svg__cubic_end_tangent(const svg_Point p[4]) {
    svg_Point tangent = {0};
    _Bool found = 0;
    for (int i = 2; i >= 0 && !found; i -= 1) {
        svg_Point direction = { p[3].x - p[i].x, p[3].y - p[i].y };
        float length = SVG_SQRTF(direction.x * direction.x + direction.y * direction.y);
        found = length > 1e-6f;
        if (found) tangent = (svg_Point){ direction.x / length, direction.y / length };
    }
    return tangent;
}

static void svg__stroke_join(svg__Parser *svg, const svg__State *state, svg_Point corner, svg_Point tangent_in, svg_Point tangent_out) {
    float cross = tangent_in.x * tangent_out.y - tangent_in.y * tangent_out.x;
    float dot = tangent_in.x * tangent_out.x + tangent_in.y * tangent_out.y;
    _Bool is_smooth = dot > 0 && svg__absolute(cross) < 1e-3f;
    _Bool is_inner_side = !is_smooth && cross < 0;
    float half_width = 0.5f * state->stroke_width;
    svg_Point end = { corner.x + half_width * tangent_out.y, corner.y - half_width * tangent_out.x };
    if (is_inner_side) {
        svg__line_to(svg, corner);
        svg__line_to(svg, end);
    }
    _Bool is_outer_side = !is_smooth && !is_inner_side;
    if (is_outer_side) switch (state->stroke_line_join) {
        case svg__Line_Join_ROUND: {
            svg__arc_to(svg, half_width, half_width, 0, 0, 1, end);
        } break;
        case svg__Line_Join_MITER: {
            _Bool is_within_limit = 2.f <= state->stroke_miter_limit * state->stroke_miter_limit * (1.f + dot);
            if (is_within_limit) {
                float scale = half_width / (1.f + dot);
                svg__line_to(svg, (svg_Point){ corner.x + scale * (tangent_in.y + tangent_out.y), corner.y - scale * (tangent_in.x + tangent_out.x) });
            }
            svg__line_to(svg, end);
        } break;
        case svg__Line_Join_BEVEL: {
            svg__line_to(svg, end);
        } break;
        default: SVG_ASSERT(0 && "unreachable"); break;
    }
}

static void svg__skip_whitespace(svg_String *string) {
    while (string->start < string->end && svg__is_whitespace(string->start[0])) string->start += 1;
}

static svg_String svg__read_name(svg_String *string) {
    svg_String name = { string->start, string->start };
    while (name.end < string->end && !svg__is_whitespace(name.end[0]) && name.end[0] != '/' && name.end[0] != '>' && name.end[0] != '=') name.end += 1;
    string->start = name.end;
    return name;
}

static void svg__add_shape(svg__Parser *svg, svg__Paint_Source source, float opacity, const float transform[6], unsigned first_contour, unsigned contour_count) {
    _Bool is_drawn = svg->image.error == svg_Error_OK && contour_count > 0 && source.kind != svg_Paint_Kind_NONE;
    if (is_drawn) {
        const svg__Gradient_Definition *definition = 0;
        _Bool is_gradient = source.kind == svg_Paint_Kind_GRADIENT;
        for (unsigned i = 0; is_gradient && i < svg->gradient_definition_count; i += 1) {
            svg_String candidate = svg->gradient_definitions[i].id;
            long long length = candidate.end - candidate.start;
            _Bool equal = length == source.gradient_id.end - source.gradient_id.start;
            for (long long c = 0; equal && c < length; c += 1) equal = candidate.start[c] == source.gradient_id.start[c];
            if (equal) definition = &svg->gradient_definitions[i];
        }
        _Bool has_gradient_colors = definition != 0 && definition->stop_count >= 2;
        if (is_gradient && !has_gradient_colors) SVG_ASSERT(0 && "TODO(felix)");
        svg_Paint paint = { .kind = source.kind, .color = source.color };
        if (is_gradient && definition == 0) paint.kind = svg_Paint_Kind_NONE;

        if (definition != 0) {
            float shape_width = svg->shape_right - svg->shape_left;
            float shape_height = svg->shape_bottom - svg->shape_top;
            float image_from_shape_fraction[6] = { shape_width, 0, 0, shape_height, svg->shape_left, svg->shape_top };
            float dx = definition->x2 - definition->x1;
            float dy = definition->y2 - definition->y1;
            float axis[6] = { dx, dy, -dy, dx, definition->x1, definition->y1 };
            float unit_to_image[6] = {0};
            svg__matrix_multiply(unit_to_image, transform, image_from_shape_fraction);
            svg__matrix_multiply(unit_to_image, unit_to_image, axis);

            svg_Gradient gradient = { .first_stop = definition->first_stop, .stop_count = definition->stop_count };
            const float *m = unit_to_image;
            float determinant = m[0] * m[3] - m[1] * m[2];
            _Bool is_invertible = determinant > 1e-12f || determinant < -1e-12f;
            if (is_invertible) {
                float inverse_determinant = 1.f / determinant;
                gradient.gradient_from_image[0] = m[3] * inverse_determinant;
                gradient.gradient_from_image[1] = -m[1] * inverse_determinant;
                gradient.gradient_from_image[2] = -m[2] * inverse_determinant;
                gradient.gradient_from_image[3] = m[0] * inverse_determinant;
                gradient.gradient_from_image[4] = (m[2] * m[5] - m[3] * m[4]) * inverse_determinant;
                gradient.gradient_from_image[5] = (m[1] * m[4] - m[0] * m[5]) * inverse_determinant;
            } else SVG_ASSERT(0 && "TODO(felix)");
            svg->image.gradients[svg->image.gradient_count] = gradient;
            paint.gradient = svg->image.gradient_count;
            svg->image.gradient_count += 1;
        }

        svg->image.shapes[svg->image.shape_count] = (svg_Shape){
            .first_contour = first_contour,
            .contour_count = contour_count,
            .fill = paint,
            .fill_opacity = opacity,
        };
        svg->image.shape_count += 1;
    }
}

SVG_FUNCTION svg_Error svg_draw(svg_Image image, unsigned current_color, unsigned *pixels, int width, int height) {
    if (width > SVG_MAX_DRAW_WIDTH) return svg_Error_OUT_OF_MEMORY;

    enum { THIN_ROW_COUNT = 16 };
    svg_Error error = svg_Error_OK;
    float scale_x = (float)width / image.width;
    float scale_y = (float)height / image.height;

    float coverage[SVG_MAX_DRAW_WIDTH] = {0};
    struct { float x; int winding; } crossings[SVG_MAX_DRAW_CROSSINGS] = {0};
    int row_count = (int)image.shape_count * height;
    for (int row = 0; error == svg_Error_OK && row < row_count; row += 1) {
        for (int x = 0; x < width; x += 1) coverage[x] = 0;

        svg_Shape shape = image.shapes[row / height];
        int y = row % height;
        for (int thin_row = 0; thin_row < THIN_ROW_COUNT; thin_row += 1) {
            float image_y = ((float)y + ((float)thin_row + 0.5f) / (float)THIN_ROW_COUNT) / scale_y;
            int crossing_count = 0;

            for (unsigned c = 0; c < shape.contour_count; c += 1) {
                svg_Contour contour = image.contours[shape.first_contour + c];
                const svg_Point *points = &image.points[contour.first_point];
                for (unsigned first = 0; first < contour.point_count; first += 3) {
                    _Bool is_closing_line = first + 3 >= contour.point_count;
                    const svg_Point *p0 = &points[first];
                    const svg_Point *p1 = is_closing_line ? p0 : p0 + 1;
                    const svg_Point *p2 = is_closing_line ? points : p0 + 2;
                    const svg_Point *p3 = is_closing_line ? points : p0 + 3;
                    int points_above = (p0->y <= image_y) + (p1->y <= image_y) + (p2->y <= image_y) + (p3->y <= image_y);
                    _Bool may_cross = points_above != 0 && points_above != 4;

                    svg_Point p[4] = {0};
                    if (may_cross) {
                        p[0] = (svg_Point){ p0->x * scale_x, p0->y };
                        p[1] = (svg_Point){ p1->x * scale_x, p1->y };
                        p[2] = (svg_Point){ p2->x * scale_x, p2->y };
                        p[3] = (svg_Point){ p3->x * scale_x, p3->y };
                    }

                    int line_count = 0;
                    if (may_cross && is_closing_line) line_count = 1;
                    if (may_cross && !is_closing_line) {
                        float distance_from_curve_max = 0.02f;
                        float bend_x = svg__absolute(p[0].x - 2.f * p[1].x + p[2].x) + svg__absolute(p[1].x - 2.f * p[2].x + p[3].x);
                        float bend_y = svg__absolute(p[0].y - 2.f * p[1].y + p[2].y) + svg__absolute(p[1].y - 2.f * p[2].y + p[3].y);
                        line_count = 1 + (int)SVG_SQRTF(0.75f * (bend_x + bend_y * scale_y) / distance_from_curve_max);
                    }

                    svg_Point start = p[0];
                    for (int line = 1; line <= line_count; line += 1) {
                        float t = (float)line / (float)line_count;
                        float s = 1.f - t;
                        float weights[4] = { s * s * s, 3.f * s * s * t, 3.f * s * t * t, t * t * t };
                        svg_Point end = {0};
                        for (int i = 0; i < 4; i += 1) {
                            end.x += weights[i] * p[i].x;
                            end.y += weights[i] * p[i].y;
                        }
                        if (line == line_count) end = p[3];

                        _Bool starts_above = start.y <= image_y;
                        _Bool ends_above = end.y <= image_y;
                        _Bool crosses = starts_above != ends_above;
                        _Bool has_room = crossing_count < SVG_MAX_DRAW_CROSSINGS;
                        if (crosses && !has_room) error = svg_Error_OUT_OF_MEMORY;
                        if (crosses && has_room) {
                            float crossing_x = start.x + (image_y - start.y) * (end.x - start.x) / (end.y - start.y);
                            int place = crossing_count;
                            for (; place > 0 && crossings[place - 1].x > crossing_x; place -= 1) crossings[place] = crossings[place - 1];
                            crossings[place].x = crossing_x;
                            crossings[place].winding = starts_above ? 1 : -1;
                            crossing_count += 1;
                        }
                        start = end;
                    }
                }
            }

            int winding = 0;
            for (int i = 0; i + 1 < crossing_count; i += 1) {
                winding += crossings[i].winding;
                float left = crossings[i].x < 0 ? 0 : crossings[i].x;
                float right = crossings[i + 1].x > (float)width ? (float)width : crossings[i + 1].x;
                _Bool is_inside = winding != 0 && left < right;
                for (int x = (int)left; x < width && is_inside && (float)x < right; x += 1) {
                    float covered_left = left > (float)x ? left : (float)x;
                    float covered_right = right < (float)(x + 1) ? right : (float)(x + 1);
                    coverage[x] += (covered_right - covered_left) / (float)THIN_ROW_COUNT;
                }
            }
        }

        for (int x = 0; x < width; x += 1) {
            if (coverage[x] > 0) {
                unsigned color = shape.fill.kind == svg_Paint_Kind_CURRENT_COLOR ? current_color : shape.fill.color;
                float source[4] = {0};
                for (int i = 0; i < 4; i += 1) source[i] = (float)(color >> (24 - 8 * i) & 0xff);

                if (shape.fill.kind == svg_Paint_Kind_GRADIENT) {
                    svg_Gradient gradient = image.gradients[shape.fill.gradient];
                    const svg_Gradient_Stop *stops = &image.stops[gradient.first_stop];
                    svg_Point pixel_centre = { ((float)x + 0.5f) / scale_x, ((float)y + 0.5f) / scale_y };
                    float offset = svg__matrix_apply(gradient.gradient_from_image, pixel_centre).x;
                    unsigned next = 0;
                    while (next < gradient.stop_count && stops[next].offset <= offset) next += 1;
                    svg_Gradient_Stop before = stops[next == 0 ? 0 : next - 1];
                    unsigned last_stop = gradient.stop_count - 1;
                    svg_Gradient_Stop after = stops[next > last_stop ? last_stop : next];
                    float distance = after.offset - before.offset;
                    float after_fraction = distance > 0 ? (offset - before.offset) / distance : 0;
                    for (int i = 0; i < 4; i += 1) {
                        float before_channel = (float)(before.color >> (24 - 8 * i) & 0xff);
                        float after_channel = (float)(after.color >> (24 - 8 * i) & 0xff);
                        source[i] = before_channel + after_fraction * (after_channel - before_channel);
                    }
                }

                unsigned *pixel = &pixels[y * width + x];
                float source_alpha = coverage[x] * shape.fill_opacity * source[3] / 255.f;
                float kept_alpha = (1.f - source_alpha) * (float)(*pixel & 0xff) / 255.f;
                float alpha = source_alpha + kept_alpha;
                unsigned result = (unsigned)(alpha * 255.f + 0.5f);
                if (result > 255) result = 255;
                for (int i = 0; alpha > 0 && i < 3; i += 1) {
                    int shift = 24 - 8 * i;
                    float channel = (source[i] * source_alpha + (float)(*pixel >> shift & 0xff) * kept_alpha) / alpha;
                    result |= (unsigned)(channel + 0.5f) << shift;
                }
                *pixel = result;
            }
        }
    }
    return error;
}

SVG_FUNCTION svg_Image svg_parse(const char *data, unsigned long long size, void *memory, unsigned long long memory_size) {
    unsigned long long element_count_max = 0;
    for (unsigned long long i = 0; i < size; i += 1) element_count_max += data[i] == '<';
    enum { SHAPES_PER_ELEMENT_MAX = 2, GRADIENTS_PER_ELEMENT_MAX = 2, STOPS_PER_ELEMENT_MAX = 1 };
    unsigned long long shape_capacity = element_count_max * SHAPES_PER_ELEMENT_MAX;
    unsigned long long gradient_capacity = element_count_max * GRADIENTS_PER_ELEMENT_MAX;
    unsigned long long stop_capacity = element_count_max * STOPS_PER_ELEMENT_MAX;
    unsigned long long size_for_elements = shape_capacity * sizeof(svg_Shape) + gradient_capacity * sizeof(svg_Gradient) + stop_capacity * sizeof(svg_Gradient_Stop);

    svg__Parser parser = {0};
    svg__Parser *svg = &parser;
    if (size_for_elements > memory_size) svg->image.error = svg_Error_OUT_OF_MEMORY;
    else {
        unsigned long long point_capacity = (memory_size - size_for_elements) / (sizeof(svg_Contour) + sizeof(svg_Point));
        svg->point_capacity = (unsigned)point_capacity;
        svg->contour_capacity = svg->point_capacity;
        svg->image.shapes = memory;
        svg->image.gradients = (svg_Gradient *)(svg->image.shapes + shape_capacity);
        svg->image.stops = (svg_Gradient_Stop *)(svg->image.gradients + gradient_capacity);
        svg->image.contours = (svg_Contour *)(svg->image.stops + stop_capacity);
        svg->image.points = (svg_Point *)(svg->image.contours + svg->contour_capacity);
    }

    svg->states[0] = (svg__State){
        .transform = { 1, 0, 0, 1, 0, 0 },
        .fill = { .kind = svg_Paint_Kind_COLOR, .color = 0x000000ff },
        .fill_opacity = 1,
        .stroke_opacity = 1,
        .stroke_width = 1,
        .stroke_miter_limit = 4,
    };

    svg_String rest = { data, data + size };
    svg__skip_whitespace(&rest);
    for (unsigned long long tag_number = 0; tag_number < size && svg->image.error == svg_Error_OK && rest.start < rest.end; tag_number += 1) {
        _Bool is_tag = rest.end - rest.start >= 2 && rest.start[0] == '<';
        char after_bracket = is_tag ? rest.start[1] : 0;
        _Bool is_markup = after_bracket == '!' || after_bracket == '?';
        if (!is_tag || is_markup) {
            svg->image.error = svg_Error_SYNTAX;
            SVG_ASSERT(0 && "TODO(felix)");
        }

        _Bool is_close_tag = after_bracket == '/';
        if (is_close_tag) {
            rest.start += 2;
            (void)svg__read_name(&rest);
            svg__skip_whitespace(&rest);
            _Bool is_closed = rest.start < rest.end && rest.start[0] == '>';
            if (is_closed) rest.start += 1;
            else svg->image.error = svg_Error_SYNTAX;
            if (svg->depth <= 0) svg->image.error = svg_Error_UNBALANCED_ELEMENTS;
            else svg->depth -= 1;
        }

        _Bool has_room = svg->depth + 1 < SVG_MAX_DEPTH;
        _Bool is_open_tag = is_tag && !is_markup && !is_close_tag;
        if (is_open_tag && !has_room) svg->image.error = svg_Error_TOO_DEEP;
        if (is_open_tag && has_room) {
            rest.start += 1;
            svg_String name = svg__read_name(&rest);
            const svg__State *parent = &svg->states[svg->depth];
            svg->depth += 1;
            svg__State *state = &svg->states[svg->depth];
            *state = *parent;
            state->gradient_definition_id = 0;

            _Bool is_root = svg__equals(name, "svg") && svg->depth == 1;
            _Bool is_path = svg__equals(name, "path");
            _Bool is_rectangle = svg__equals(name, "rect");
            _Bool is_container = svg__equals(name, "g") || svg__equals(name, "defs");
            _Bool is_gradient = svg__equals(name, "linearGradient");
            _Bool is_stop = svg__equals(name, "stop") && parent->gradient_definition_id != 0;
            _Bool is_known = is_root || is_path || is_rectangle || is_container || is_gradient || is_stop;
            if (!is_known) SVG_ASSERT(0 && "TODO(felix)");

            svg_String id = {0};
            svg_String path_data = {0};
            float x = 0, y = 0, width = 0, height = 0, rx = 0, x1 = 0, y1 = 0, x2 = 1, y2 = 0, offset = 0;
            float view_box[4] = {0};
            _Bool has_view_box = 0;
            unsigned stop_color = 0x000000ff;
            float local_transform[6] = { 1, 0, 0, 1, 0, 0 };
            _Bool reads_attributes = 1;
            for (unsigned long long attribute_number = 0; reads_attributes && attribute_number <= size; attribute_number += 1) {
                svg__skip_whitespace(&rest);
                svg_String attribute_name = svg__read_name(&rest);
                reads_attributes = attribute_name.start < attribute_name.end;

                svg__skip_whitespace(&rest);
                _Bool has_equals = reads_attributes && rest.start < rest.end && rest.start[0] == '=';
                if (has_equals) rest.start += 1;
                svg__skip_whitespace(&rest);
                if (has_equals && rest.start < rest.end && rest.start[0] == '\'') SVG_ASSERT(0 && "TODO(felix)");
                _Bool has_quote = has_equals && rest.start < rest.end && rest.start[0] == '"';
                svg_String value = {0};
                if (has_quote) {
                    value = (svg_String){ rest.start + 1, rest.start + 1 };
                    while (value.end < rest.end && value.end[0] != '"') value.end += 1;
                }
                _Bool has_value = has_quote && value.end < rest.end;
                if (has_value) rest.start = value.end + 1;
                if (reads_attributes && !has_value) {
                    svg->image.error = svg_Error_SYNTAX;
                    reads_attributes = 0;
                }

                if (reads_attributes) {
                    if (svg__equals(attribute_name, "xmlns")) {}
                    else if (svg__equals(attribute_name, "transform")) {
                        svg__skip_separators(&value);
                        _Bool ok = 1;
                        for (unsigned long long function_number = 0; function_number < size && ok && value.start < value.end; function_number += 1) {
                            svg_String function_name = { value.start, value.start };
                            while (function_name.end < value.end && 'a' <= (*function_name.end | 0x20) && (*function_name.end | 0x20) <= 'z') function_name.end += 1;
                            value.start = function_name.end;
                            svg__skip_separators(&value);
                            ok = value.start < value.end && value.start[0] == '(';
                            float arguments[2] = {0};
                            int argument_count = 0;
                            if (ok) {
                                value.start += 1;
                                _Bool has_number = 1;
                                for (int argument_index = 0; has_number && argument_index < 2; argument_index += 1) {
                                    float number = svg__read_number(&value, &has_number);
                                    if (has_number) {
                                        arguments[argument_count] = number;
                                        argument_count += 1;
                                    }
                                }
                                svg__skip_separators(&value);
                                ok = value.start < value.end && value.start[0] == ')';
                                if (ok) value.start += 1;
                            }

                            float step[6] = { 1, 0, 0, 1, 0, 0 };
                            if (ok && svg__equals(function_name, "translate")) {
                                step[4] = arguments[0];
                                step[5] = argument_count > 1 ? arguments[1] : 0;
                            } else if (ok && svg__equals(function_name, "rotate") && argument_count == 1) {
                                float angle = arguments[0] * (SVG__PI / 180.f);
                                float cosine = SVG_COSF(angle);
                                step[0] = cosine;
                                float sine = SVG_SINF(angle);
                                step[1] = sine;
                                step[2] = -sine;
                                step[3] = cosine;
                            } else SVG_ASSERT(0 && "TODO(felix)");
                            svg__matrix_multiply(local_transform, local_transform, step);
                            svg__skip_separators(&value);
                        }
                    }
                    else if (svg__equals(attribute_name, "fill")) state->fill = svg__read_paint(value);
                    else if (svg__equals(attribute_name, "fill-opacity")) state->fill_opacity = svg__read_opacity(value);
                    else if (svg__equals(attribute_name, "stroke")) state->stroke = svg__read_paint(value);
                    else if (svg__equals(attribute_name, "stroke-opacity")) state->stroke_opacity = svg__read_opacity(value);
                    else if (svg__equals(attribute_name, "stroke-width")) state->stroke_width = svg__read_single_number(value);
                    else if (svg__equals(attribute_name, "stroke-miterlimit")) state->stroke_miter_limit = svg__read_single_number(value);
                    else if (svg__equals(attribute_name, "stroke-linecap")) {
                        if (svg__equals(value, "butt")) state->stroke_line_cap = svg__Line_Cap_BUTT;
                        else if (svg__equals(value, "round")) state->stroke_line_cap = svg__Line_Cap_ROUND;
                        else if (svg__equals(value, "square")) state->stroke_line_cap = svg__Line_Cap_SQUARE;
                        else svg->image.error = svg_Error_SYNTAX;
                    }
                    else if (svg__equals(attribute_name, "stroke-linejoin")) {
                        if (svg__equals(value, "miter")) state->stroke_line_join = svg__Line_Join_MITER;
                        else if (svg__equals(value, "bevel")) state->stroke_line_join = svg__Line_Join_BEVEL;
                        else if (svg__equals(value, "round")) state->stroke_line_join = svg__Line_Join_ROUND;
                        else svg->image.error = svg_Error_SYNTAX;
                    }
                    else if (svg__equals(attribute_name, "id")) id = value;
                    else if (svg__equals(attribute_name, "d")) path_data = value;
                    else if (svg__equals(attribute_name, "x")) x = svg__read_single_number(value);
                    else if (svg__equals(attribute_name, "y")) y = svg__read_single_number(value);
                    else if (svg__equals(attribute_name, "width")) width = svg__read_single_number(value);
                    else if (svg__equals(attribute_name, "height")) height = svg__read_single_number(value);
                    else if (svg__equals(attribute_name, "rx")) rx = svg__read_single_number(value);
                    else if (svg__equals(attribute_name, "x1")) x1 = svg__read_single_number(value);
                    else if (svg__equals(attribute_name, "y1")) y1 = svg__read_single_number(value);
                    else if (svg__equals(attribute_name, "x2")) x2 = svg__read_single_number(value);
                    else if (svg__equals(attribute_name, "y2")) y2 = svg__read_single_number(value);
                    else if (svg__equals(attribute_name, "offset")) offset = svg__read_single_number(value);
                    else if (svg__equals(attribute_name, "stop-color")) stop_color = svg__read_color(value);
                    else if (svg__equals(attribute_name, "viewBox")) {
                        _Bool ok = 1;
                        for (int v = 0; ok && v < 4; v += 1) view_box[v] = svg__read_number(&value, &ok);
                        has_view_box = ok;
                    } else SVG_ASSERT(0 && "TODO(felix)");
                }
            }
            svg__matrix_multiply(state->transform, parent->transform, local_transform);

            _Bool is_self_closing = rest.end - rest.start >= 2 && rest.start[0] == '/' && rest.start[1] == '>';
            _Bool is_open = rest.start < rest.end && rest.start[0] == '>';
            if (is_self_closing) rest.start += 2;
            if (is_open) rest.start += 1;
            if (!is_self_closing && !is_open) svg->image.error = svg_Error_SYNTAX;

            if (is_root) {
                _Bool view_box_matches_size = svg__absolute(view_box[0]) < 1e-6f && svg__absolute(view_box[1]) < 1e-6f && svg__absolute(view_box[2] - width) < 1e-6f && svg__absolute(view_box[3] - height) < 1e-6f;
                _Bool view_box_is_size = !has_view_box || view_box_matches_size;
                if (width <= 0 || height <= 0 || !view_box_is_size) SVG_ASSERT(0 && "TODO(felix)");
                svg->image.width = width;
                svg->image.height = height;
            }

            if (is_gradient) {
                _Bool has_definition_room = svg->gradient_definition_count < SVG_MAX_GRADIENT_DEFINITIONS;
                if (!has_definition_room) svg->image.error = svg_Error_OUT_OF_MEMORY;
                if (has_definition_room) {
                    svg->gradient_definitions[svg->gradient_definition_count] = (svg__Gradient_Definition){
                        .id = id,
                        .x1 = x1, .y1 = y1, .x2 = x2, .y2 = y2,
                        .first_stop = svg->image.stop_count,
                    };
                    svg->gradient_definition_count += 1;
                    state->gradient_definition_id = svg->gradient_definition_count;
                }
            }

            if (is_stop) {
                svg__Gradient_Definition *definition = &svg->gradient_definitions[parent->gradient_definition_id - 1];
                float clamped_offset = offset < 0 ? 0 : offset > 1 ? 1 : offset;
                svg->image.stops[svg->image.stop_count] = (svg_Gradient_Stop){ .offset = clamped_offset, .color = stop_color };
                svg->image.stop_count += 1;
                definition->stop_count += 1;
            }

            _Bool is_shape = is_path || is_rectangle;
            _Bool draws_shape = is_shape && svg->image.error == svg_Error_OK;
            if (draws_shape) {
                unsigned first_contour = svg->image.contour_count;
                unsigned first_point = svg->image.point_count;
                svg->shape_left = svg->shape_top = 1e30f;
                svg->shape_right = svg->shape_bottom = -1e30f;
                svg->has_open_contour = 0;
                svg->current_point = (svg_Point){0};

                if (is_path) {
                    svg__skip_separators(&path_data);
                    char command = 0;
                    _Bool ok = 1;
                    for (unsigned long long command_number = 0; command_number < size && ok && path_data.start < path_data.end && svg->image.error == svg_Error_OK; command_number += 1) {
                        const char *iteration_start = path_data.start;
                        char c = path_data.start[0];
                        char lowercase = (char)(c | 0x20);
                        _Bool is_command = 'a' <= lowercase && lowercase <= 'z';
                        if (is_command) {
                            command = c;
                            path_data.start += 1;
                        }
                        float n[7] = {0};
                        switch (command) {
                            case 'M': {
                                n[0] = svg__read_number(&path_data, &ok);
                                if (ok) n[1] = svg__read_number(&path_data, &ok);
                                if (ok) {
                                    svg__move_to(svg, (svg_Point){ n[0], n[1] });
                                    command = 'L';
                                }
                            } break;
                            case 'L': {
                                n[0] = svg__read_number(&path_data, &ok);
                                if (ok) n[1] = svg__read_number(&path_data, &ok);
                                if (ok) svg__line_to(svg, (svg_Point){ n[0], n[1] });
                            } break;
                            case 'H': {
                                n[0] = svg__read_number(&path_data, &ok);
                                if (ok) svg__line_to(svg, (svg_Point){ n[0], svg->current_point.y });
                            } break;
                            case 'V': {
                                n[0] = svg__read_number(&path_data, &ok);
                                if (ok) svg__line_to(svg, (svg_Point){ svg->current_point.x, n[0] });
                            } break;
                            case 'C': {
                                for (int i = 0; ok && i < 6; i += 1) n[i] = svg__read_number(&path_data, &ok);
                                if (ok) svg__cubic_to(svg, (svg_Point){ n[0], n[1] }, (svg_Point){ n[2], n[3] }, (svg_Point){ n[4], n[5] });
                            } break;
                            case 'Q': {
                                for (int i = 0; ok && i < 4; i += 1) n[i] = svg__read_number(&path_data, &ok);
                                if (ok) {
                                    svg_Point start = svg->current_point;
                                    svg_Point control = { n[0], n[1] };
                                    svg_Point control_1 = { start.x + 2.f / 3.f * (control.x - start.x), start.y + 2.f / 3.f * (control.y - start.y) };
                                    svg_Point end = { n[2], n[3] };
                                    svg_Point control_2 = { end.x + 2.f / 3.f * (control.x - end.x), end.y + 2.f / 3.f * (control.y - end.y) };
                                    svg__cubic_to(svg, control_1, control_2, end);
                                }
                            } break;
                            case 'A': {
                                for (int i = 0; ok && i < 3; i += 1) n[i] = svg__read_number(&path_data, &ok);
                                _Bool flags[2] = {0};
                                if (ok) flags[0] = svg__read_flag(&path_data, &ok);
                                if (ok) flags[1] = svg__read_flag(&path_data, &ok);
                                for (int i = 3; ok && i < 5; i += 1) n[i] = svg__read_number(&path_data, &ok);
                                if (ok) svg__arc_to(svg, n[0], n[1], n[2], flags[0], flags[1], (svg_Point){ n[3], n[4] });
                            } break;
                            case 'Z': {
                                svg__close(svg);
                            } break;
                            default: {
                                ok = 0;
                                SVG_ASSERT(0 && "TODO(felix)");
                            } break;
                        }
                        svg__skip_separators(&path_data);
                        if (path_data.start == iteration_start) ok = 0;
                    }
                    if (!ok && svg->image.error == svg_Error_OK) svg->image.error = svg_Error_SYNTAX;
                }
                if (is_rectangle && width > 0 && height > 0) svg__rectangle(svg, x, y, width, height, rx);

                unsigned contour_count = svg->image.contour_count - first_contour;
                _Bool has_stroke = state->stroke.kind != svg_Paint_Kind_NONE && state->stroke_width > 0;
                float left = svg->shape_left, top = svg->shape_top, right = svg->shape_right, bottom = svg->shape_bottom;
                for (unsigned contour_offset = 0; has_stroke && contour_offset < contour_count; contour_offset += 1) {
                    _Bool has_length = 0;
                    svg_Contour contour = svg->image.contours[first_contour + contour_offset];
                    const svg_Point *points = &svg->image.points[contour.first_point];
                    for (unsigned i = 1; i < contour.point_count; i += 1) {
                        has_length = has_length || svg__absolute(points[i].x - points[0].x) > 1e-6f || svg__absolute(points[i].y - points[0].y) > 1e-6f;
                    }

                    unsigned segment_count = contour.point_count / 3;
                    _Bool is_dot = segment_count > 0 && !has_length && state->stroke_line_cap != svg__Line_Cap_BUTT;
                    float half_width = 0.5f * state->stroke_width;
                    if (is_dot) {
                        svg_Point centre = points[0];
                        _Bool is_round = state->stroke_line_cap == svg__Line_Cap_ROUND;
                        svg__rectangle(svg, centre.x - half_width, centre.y - half_width, state->stroke_width, state->stroke_width, is_round ? half_width : 0);
                    }

                    for (int is_backward = 0; has_length && is_backward < 2; is_backward += 1) {
                        _Bool has_started = 0;
                        svg_Point first_tangent = {0};
                        svg_Point last_tangent = {0};
                        svg_Point last_point = {0};
                        for (unsigned segment = 0; segment < segment_count; segment += 1) {
                            unsigned first = 3 * (is_backward ? segment_count - 1 - segment : segment);
                            svg_Point p[4] = {0};
                            for (unsigned i = 0; i < 4; i += 1) p[i] = points[first + (is_backward ? 3 - i : i)];
                            svg_Point reversed[4] = { p[3], p[2], p[1], p[0] };
                            svg_Point start_tangent = svg__cubic_end_tangent(reversed);
                            start_tangent = (svg_Point){ -start_tangent.x, -start_tangent.y };

                            svg_Point end_tangent = svg__cubic_end_tangent(p);
                            _Bool segment_has_length = svg__absolute(end_tangent.x) + svg__absolute(end_tangent.y) > 0;
                            if (segment_has_length) {
                                if (has_started) svg__stroke_join(svg, state, p[0], last_tangent, start_tangent);
                                else {
                                    _Bool starts_contour = !is_backward || contour.is_closed;
                                    if (starts_contour) svg__move_to(svg, (svg_Point){ p[0].x + half_width * start_tangent.y, p[0].y - half_width * start_tangent.x });
                                    first_tangent = start_tangent;
                                    has_started = 1;
                                }

                                enum { PIECE_COUNT_MAX = 64, ERROR_SAMPLE_COUNT = 3 };
                                float tolerance = 0.002f * half_width;
                                int piece_count = 0;
                                _Bool is_accurate = 0;
                                for (int doubled_count = 0; doubled_count < PIECE_COUNT_MAX && !is_accurate && piece_count < PIECE_COUNT_MAX; doubled_count += 1) {
                                    piece_count = piece_count == 0 ? 1 : piece_count * 2;
                                    is_accurate = 1;
                                    for (int piece = 0; is_accurate && piece < piece_count; piece += 1) {
                                        float step = 1.f / (float)piece_count;
                                        svg__Offset start = svg__cubic_offset(p, (float)piece * step, half_width);
                                        svg__Offset end = svg__cubic_offset(p, (float)(piece + 1) * step, half_width);
                                        for (int sample = 1; is_accurate && sample <= ERROR_SAMPLE_COUNT; sample += 1) {
                                            float t = (float)sample / (float)(ERROR_SAMPLE_COUNT + 1);
                                            float s = 1.f - t;
                                            float start_weight = s * s * (1.f + 2.f * t), end_weight = t * t * (1.f + 2.f * s);
                                            float start_derivative_weight = step * s * s * t, end_derivative_weight = -step * t * t * s;
                                            svg__Offset exact = svg__cubic_offset(p, ((float)piece + t) * step, half_width);
                                            float error_x = start_weight * start.position.x + end_weight * end.position.x + start_derivative_weight * start.derivative.x + end_derivative_weight * end.derivative.x - exact.position.x;
                                            float error_y = start_weight * start.position.y + end_weight * end.position.y + start_derivative_weight * start.derivative.y + end_derivative_weight * end.derivative.y - exact.position.y;
                                            is_accurate = error_x * error_x + error_y * error_y <= tolerance * tolerance;
                                        }
                                    }
                                }

                                float third_of_step = 1.f / (3.f * (float)piece_count);
                                for (int piece = 0; piece < piece_count; piece += 1) {
                                    svg__Offset start = svg__cubic_offset(p, (float)piece / (float)piece_count, half_width);
                                    svg_Point control_1 = { start.position.x + third_of_step * start.derivative.x, start.position.y + third_of_step * start.derivative.y };
                                    svg__Offset end = svg__cubic_offset(p, (float)(piece + 1) / (float)piece_count, half_width);
                                    svg_Point control_2 = { end.position.x - third_of_step * end.derivative.x, end.position.y - third_of_step * end.derivative.y };

                                    svg_Point curve_start = svg__cubic_offset(p, (float)piece / (float)piece_count, 0).position;
                                    svg_Point curve_end = svg__cubic_offset(p, (float)(piece + 1) / (float)piece_count, 0).position;
                                    svg_Point curve_chord = { curve_end.x - curve_start.x, curve_end.y - curve_start.y };
                                    svg_Point offset_chord = { end.position.x - start.position.x, end.position.y - start.position.y };
                                    _Bool bends_tighter_than_half_width = curve_chord.x * offset_chord.x + curve_chord.y * offset_chord.y < 0;
                                    if (bends_tighter_than_half_width) {
                                        float curve_length = SVG_SQRTF(curve_chord.x * curve_chord.x + curve_chord.y * curve_chord.y);
                                        float offset_length = SVG_SQRTF(offset_chord.x * offset_chord.x + offset_chord.y * offset_chord.y);
                                        float pivot_fraction = curve_length / (curve_length + offset_length);
                                        svg_Point pivot = { curve_start.x + pivot_fraction * (start.position.x - curve_start.x), curve_start.y + pivot_fraction * (start.position.y - curve_start.y) };
                                        svg__line_to(svg, pivot);
                                        svg__line_to(svg, end.position);
                                        svg__cubic_to(svg, control_2, control_1, start.position);
                                        svg__line_to(svg, pivot);
                                        svg__line_to(svg, end.position);
                                    } else svg__cubic_to(svg, control_1, control_2, end.position);
                                }
                                last_tangent = end_tangent;
                                last_point = p[3];
                            }
                        }

                        if (contour.is_closed) {
                            svg__stroke_join(svg, state, last_point, last_tangent, first_tangent);
                            svg__close(svg);
                        } else {
                            svg_Point forward = { half_width * last_tangent.x, half_width * last_tangent.y };
                            svg_Point side = { forward.y, -forward.x };
                            svg_Point end = { last_point.x - side.x, last_point.y - side.y };
                            switch (state->stroke_line_cap) {
                                case svg__Line_Cap_ROUND: {
                                    svg__arc_to(svg, half_width, half_width, 0, 0, 1, (svg_Point){ last_point.x + forward.x, last_point.y + forward.y });
                                    svg__arc_to(svg, half_width, half_width, 0, 0, 1, end);
                                } break;
                                case svg__Line_Cap_SQUARE: {
                                    svg__line_to(svg, (svg_Point){ last_point.x + forward.x + side.x, last_point.y + forward.y + side.y });
                                    svg__line_to(svg, (svg_Point){ last_point.x + forward.x - side.x, last_point.y + forward.y - side.y });
                                    svg__line_to(svg, end);
                                } break;
                                case svg__Line_Cap_BUTT: {
                                    svg__line_to(svg, end);
                                } break;
                                default: SVG_ASSERT(0 && "unreachable"); break;
                            }
                            if (is_backward) svg__close(svg);
                        }
                    }
                }
                svg->shape_left = left;
                svg->shape_top = top;
                svg->shape_right = right;
                svg->shape_bottom = bottom;
                unsigned stroke_contour_count = svg->image.contour_count - first_contour - contour_count;

                unsigned point_count = svg->image.point_count;
                for (unsigned i = first_point; i < point_count; i += 1) svg->image.points[i] = svg__matrix_apply(state->transform, svg->image.points[i]);
                svg__add_shape(svg, state->fill, state->fill_opacity, state->transform, first_contour, contour_count);
                svg__add_shape(svg, state->stroke, state->stroke_opacity, state->transform, first_contour + contour_count, stroke_contour_count);
            }

            if (is_self_closing) svg->depth -= 1;
        }

        svg__skip_whitespace(&rest);
    }

    if (svg->depth != 0 && svg->image.error == svg_Error_OK) svg->image.error = svg_Error_UNBALANCED_ELEMENTS;
    return svg->image;
}


#endif // SVG_IMPLEMENTATION
