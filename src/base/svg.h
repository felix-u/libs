// https://github.com/felix-u 2026-11-20
// Public domain. NO WARRANTY - use at your own risk.

#if !defined(SVG_H)
#define SVG_H


#if !defined(SVG_FUNCTION)
    #define SVG_FUNCTION
#endif

#if !defined(SVG_MAX_DEPTH)
    #define SVG_MAX_DEPTH 32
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
    svg_Shape *shapes;
    unsigned shape_capacity;
    svg_Contour *contours;
    unsigned contour_capacity;
    svg_Point *points;
    unsigned point_capacity;
    svg_Gradient *gradients;
    unsigned gradient_capacity;
    svg_Gradient_Stop *stops;
    unsigned stop_capacity;
} svg_Memory;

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

SVG_FUNCTION svg_Image svg_parse(const char *data, unsigned long long size, svg_Memory memory);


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

typedef struct {
    float transform[6];
    svg__Paint_Source fill;
    float fill_opacity;
    unsigned gradient_definition_id;
} svg__State;

typedef struct {
    svg_String id;
    float x1, y1, x2, y2;
    unsigned first_stop;
    unsigned stop_count;
} svg__Gradient_Definition;

typedef struct {
    svg_Memory memory;
    svg_Image image;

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

static _Bool svg__starts_with(svg_String string, const char *literal) {
    const char *c = string.start;
    for (; c < string.end && *literal != 0 && *c == *literal; c += 1, literal += 1) {}
    return *literal == 0;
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
    while (string->start < string->end && (svg__is_whitespace(string->start[0]) || string->start[0] == ',')) string->start += 1;
}

static _Bool svg__is_digit(char c) {
    return '0' <= c && c <= '9';
}

static float svg__read_number(svg_String *string, _Bool *ok) {
    svg__skip_separators(string);
    const char *c = string->start;
    double sign = 1.0;
    if (c < string->end && (*c == '-' || *c == '+')) {
        if (*c == '-') sign = -1.0;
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

static _Bool svg__matrix_invert(float result[6], const float m[6]) {
    float determinant = m[0] * m[3] - m[1] * m[2];
    _Bool is_invertible = determinant > 1e-12f || determinant < -1e-12f;
    if (is_invertible) {
        float inverse_determinant = 1.f / determinant;
        float inverse[6] = {
            m[3] * inverse_determinant,
            -m[1] * inverse_determinant,
            -m[2] * inverse_determinant,
            m[0] * inverse_determinant,
            (m[2] * m[5] - m[3] * m[4]) * inverse_determinant,
            (m[1] * m[4] - m[0] * m[5]) * inverse_determinant,
        };
        for (int i = 0; i < 6; i += 1) result[i] = inverse[i];
    }
    return is_invertible;
}

static svg_Point svg__matrix_apply(const float m[6], svg_Point p) {
    svg_Point result = { m[0] * p.x + m[2] * p.y + m[4], m[1] * p.x + m[3] * p.y + m[5] };
    return result;
}

static void svg__read_transform(float result[6], svg_String string) {
    float transform[6] = { 1, 0, 0, 1, 0, 0 };
    _Bool ok = 1;
    svg__skip_separators(&string);
    while (ok && string.start < string.end) {
        svg_String name = { string.start, string.start };
        while (name.end < string.end && (('a' <= *name.end && *name.end <= 'z') || ('A' <= *name.end && *name.end <= 'Z'))) name.end += 1;
        string.start = name.end;
        svg__skip_separators(&string);
        ok = string.start < string.end && string.start[0] == '(';
        float arguments[2] = {0};
        int argument_count = 0;
        if (ok) {
            string.start += 1;
            _Bool has_number = 1;
            while (has_number && argument_count < 2) {
                float number = svg__read_number(&string, &has_number);
                if (has_number) {
                    arguments[argument_count] = number;
                    argument_count += 1;
                }
            }
            svg__skip_separators(&string);
            ok = string.start < string.end && string.start[0] == ')';
            if (ok) string.start += 1;
        }

        float step[6] = { 1, 0, 0, 1, 0, 0 };
        if (ok && svg__equals(name, "translate")) {
            step[4] = arguments[0];
            step[5] = argument_count > 1 ? arguments[1] : 0;
        } else if (ok && svg__equals(name, "rotate") && argument_count == 1) {
            float angle = arguments[0] * (SVG__PI / 180.f);
            float sine = SVG_SINF(angle);
            float cosine = SVG_COSF(angle);
            step[0] = cosine;
            step[1] = sine;
            step[2] = -sine;
            step[3] = cosine;
        } else SVG_ASSERT(0 && "TODO(felix)");
        svg__matrix_multiply(transform, transform, step);
        svg__skip_separators(&string);
    }
    for (int i = 0; i < 6; i += 1) result[i] = transform[i];
}

static unsigned svg__hex_digit(char c) {
    unsigned value = 0;
    if ('0' <= c && c <= '9') value = (unsigned)(c - '0');
    else if ('a' <= c && c <= 'f') value = (unsigned)(c - 'a' + 10);
    else if ('A' <= c && c <= 'F') value = (unsigned)(c - 'A' + 10);
    else SVG_ASSERT(0 && "TODO(felix)");
    return value;
}

static unsigned svg__read_color(svg_String string) {
    string = svg__trim(string);
    unsigned color = 0x000000ff;
    _Bool is_six_digit_hex = string.end - string.start == 7 && string.start[0] == '#';
    if (is_six_digit_hex) {
        unsigned value = 0;
        for (int i = 1; i < 7; i += 1) value = value << 4 | svg__hex_digit(string.start[i]);
        color = value << 8 | 0xff;
    } else SVG_ASSERT(0 && "TODO(felix)");
    return color;
}

static svg__Paint_Source svg__read_paint(svg_String string) {
    string = svg__trim(string);
    svg__Paint_Source paint = {0};
    if (svg__equals(string, "currentColor")) {
        paint.kind = svg_Paint_Kind_CURRENT_COLOR;
    } else if (svg__starts_with(string, "url(#")) {
        svg_String id = { string.start + 5, string.start + 5 };
        while (id.end < string.end && id.end[0] != ')') id.end += 1;
        if (id.end + 1 != string.end) SVG_ASSERT(0 && "TODO(felix)");
        paint = (svg__Paint_Source){ .kind = svg_Paint_Kind_GRADIENT, .gradient_id = id };
    } else paint = (svg__Paint_Source){ .kind = svg_Paint_Kind_COLOR, .color = svg__read_color(string) };
    return paint;
}

static _Bool svg__point_room(svg__Parser *svg, unsigned count) {
    _Bool has_room = svg->image.point_count + count <= svg->memory.point_capacity;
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
    _Bool has_room = svg->image.contour_count < svg->memory.contour_capacity && svg__point_room(svg, 1);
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
    }
    svg->has_open_contour = 0;
    svg->current_point = svg->contour_start;
}

static void svg__arc_to(svg__Parser *svg, float radius_x, float radius_y, float rotation_degrees, _Bool large_arc, _Bool sweep, svg_Point end) {
    svg_Point start = svg->current_point;
    float rx = radius_x < 0 ? -radius_x : radius_x;
    float ry = radius_y < 0 ? -radius_y : radius_y;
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
        float centre_x = cosine * centre_x1 - sine * centre_y1 + 0.5f * (start.x + end.x);
        float centre_y = sine * centre_x1 + cosine * centre_y1 + 0.5f * (start.y + end.y);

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
        for (int segment = 0; segment < segment_count; segment += 1) {
            float next_angle = angle + segment_angle;
            float cos_a = SVG_COSF(angle), sin_a = SVG_SINF(angle);
            float cos_b = SVG_COSF(next_angle), sin_b = SVG_SINF(next_angle);
            svg_Point ellipse_a_tangent = { -rx * sin_a, ry * cos_a };
            svg_Point ellipse_b_tangent = { -rx * sin_b, ry * cos_b };
            svg_Point ellipse_b = { rx * cos_b, ry * sin_b };
            svg_Point control_1_local = { rx * cos_a + handle * ellipse_a_tangent.x, ry * sin_a + handle * ellipse_a_tangent.y };
            svg_Point control_2_local = { ellipse_b.x - handle * ellipse_b_tangent.x, ellipse_b.y - handle * ellipse_b_tangent.y };
            svg_Point control_1 = { centre_x + cosine * control_1_local.x - sine * control_1_local.y, centre_y + sine * control_1_local.x + cosine * control_1_local.y };
            svg_Point control_2 = { centre_x + cosine * control_2_local.x - sine * control_2_local.y, centre_y + sine * control_2_local.x + cosine * control_2_local.y };
            svg_Point segment_end = segment + 1 == segment_count ? end : (svg_Point){ centre_x + cosine * ellipse_b.x - sine * ellipse_b.y, centre_y + sine * ellipse_b.x + cosine * ellipse_b.y };
            svg__cubic_to(svg, control_1, control_2, segment_end);
            angle = next_angle;
        }
    }
}

static _Bool svg__read_flag(svg_String *string, _Bool *ok) {
    svg__skip_separators(string);
    _Bool flag = 0;
    *ok = string->start < string->end && (string->start[0] == '0' || string->start[0] == '1');
    if (*ok) {
        flag = string->start[0] == '1';
        string->start += 1;
    }
    return flag;
}

static void svg__read_path(svg__Parser *svg, svg_String d) {
    char command = 0;
    _Bool ok = 1;
    svg__skip_separators(&d);
    while (ok && d.start < d.end && svg->image.error == svg_Error_OK) {
        const char *iteration_start = d.start;
        char c = d.start[0];
        _Bool is_command = ('a' <= c && c <= 'z') || ('A' <= c && c <= 'Z');
        if (is_command) {
            command = c;
            d.start += 1;
        }
        float n[7] = {0};
        _Bool flags[2] = {0};
        switch (command) {
            case 'M': {
                n[0] = svg__read_number(&d, &ok);
                if (ok) n[1] = svg__read_number(&d, &ok);
                if (ok) {
                    svg__move_to(svg, (svg_Point){ n[0], n[1] });
                    command = 'L';
                }
            } break;
            case 'L': {
                n[0] = svg__read_number(&d, &ok);
                if (ok) n[1] = svg__read_number(&d, &ok);
                if (ok) svg__line_to(svg, (svg_Point){ n[0], n[1] });
            } break;
            case 'H': {
                n[0] = svg__read_number(&d, &ok);
                if (ok) svg__line_to(svg, (svg_Point){ n[0], svg->current_point.y });
            } break;
            case 'V': {
                n[0] = svg__read_number(&d, &ok);
                if (ok) svg__line_to(svg, (svg_Point){ svg->current_point.x, n[0] });
            } break;
            case 'C': {
                for (int i = 0; ok && i < 6; i += 1) n[i] = svg__read_number(&d, &ok);
                if (ok) svg__cubic_to(svg, (svg_Point){ n[0], n[1] }, (svg_Point){ n[2], n[3] }, (svg_Point){ n[4], n[5] });
            } break;
            case 'Q': {
                for (int i = 0; ok && i < 4; i += 1) n[i] = svg__read_number(&d, &ok);
                if (ok) {
                    svg_Point start = svg->current_point;
                    svg_Point control = { n[0], n[1] };
                    svg_Point end = { n[2], n[3] };
                    svg_Point control_1 = { start.x + 2.f / 3.f * (control.x - start.x), start.y + 2.f / 3.f * (control.y - start.y) };
                    svg_Point control_2 = { end.x + 2.f / 3.f * (control.x - end.x), end.y + 2.f / 3.f * (control.y - end.y) };
                    svg__cubic_to(svg, control_1, control_2, end);
                }
            } break;
            case 'A': {
                for (int i = 0; ok && i < 3; i += 1) n[i] = svg__read_number(&d, &ok);
                if (ok) flags[0] = svg__read_flag(&d, &ok);
                if (ok) flags[1] = svg__read_flag(&d, &ok);
                for (int i = 3; ok && i < 5; i += 1) n[i] = svg__read_number(&d, &ok);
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
        svg__skip_separators(&d);
        if (d.start == iteration_start) ok = 0;
    }
    if (!ok && svg->image.error == svg_Error_OK) svg->image.error = svg_Error_SYNTAX;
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
        float quarter_circle_handle_ratio = 0.5522847f;
        float kx = quarter_circle_handle_ratio * corner_x;
        float ky = quarter_circle_handle_ratio * corner_y;
        float right = x + width;
        float bottom = y + height;
        svg__move_to(svg, (svg_Point){ x + corner_x, y });
        svg__line_to(svg, (svg_Point){ right - corner_x, y });
        svg__cubic_to(svg, (svg_Point){ right - corner_x + kx, y }, (svg_Point){ right, y + corner_y - ky }, (svg_Point){ right, y + corner_y });
        svg__line_to(svg, (svg_Point){ right, bottom - corner_y });
        svg__cubic_to(svg, (svg_Point){ right, bottom - corner_y + ky }, (svg_Point){ right - corner_x + kx, bottom }, (svg_Point){ right - corner_x, bottom });
        svg__line_to(svg, (svg_Point){ x + corner_x, bottom });
        svg__cubic_to(svg, (svg_Point){ x + corner_x - kx, bottom }, (svg_Point){ x, bottom - corner_y + ky }, (svg_Point){ x, bottom - corner_y });
        svg__line_to(svg, (svg_Point){ x, y + corner_y });
        svg__cubic_to(svg, (svg_Point){ x, y + corner_y - ky }, (svg_Point){ x + corner_x - kx, y }, (svg_Point){ x + corner_x, y });
        svg__close(svg);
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

SVG_FUNCTION svg_Image svg_parse(const char *data, unsigned long long size, svg_Memory memory) {
    svg__Parser parser = {0};
    svg__Parser *svg = &parser;
    svg->memory = memory;
    svg->image.shapes = memory.shapes;
    svg->image.contours = memory.contours;
    svg->image.points = memory.points;
    svg->image.gradients = memory.gradients;
    svg->image.stops = memory.stops;
    svg->states[0] = (svg__State){
        .transform = { 1, 0, 0, 1, 0, 0 },
        .fill = { .kind = svg_Paint_Kind_COLOR, .color = 0x000000ff },
        .fill_opacity = 1,
    };

    svg_String rest = { data, data + size };
    svg__skip_whitespace(&rest);
    while (svg->image.error == svg_Error_OK && rest.start < rest.end) {
        _Bool is_tag = rest.end - rest.start >= 2 && rest.start[0] == '<';
        _Bool is_markup = is_tag && (rest.start[1] == '!' || rest.start[1] == '?');
        _Bool is_close_tag = is_tag && rest.start[1] == '/';
        _Bool is_open_tag = is_tag && !is_markup && !is_close_tag;
        if (!is_tag || is_markup) {
            svg->image.error = svg_Error_SYNTAX;
            SVG_ASSERT(0 && "TODO(felix)");
        }

        if (is_close_tag) {
            rest.start += 2;
            svg__read_name(&rest);
            svg__skip_whitespace(&rest);
            _Bool is_closed = rest.start < rest.end && rest.start[0] == '>';
            if (is_closed) rest.start += 1;
            else svg->image.error = svg_Error_SYNTAX;
            if (svg->depth <= 0) svg->image.error = svg_Error_UNBALANCED_ELEMENTS;
            else svg->depth -= 1;
        }

        _Bool has_room = svg->depth + 1 < SVG_MAX_DEPTH;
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
            while (reads_attributes) {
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
                    else if (svg__equals(attribute_name, "transform")) svg__read_transform(local_transform, value);
                    else if (svg__equals(attribute_name, "fill")) state->fill = svg__read_paint(value);
                    else if (svg__equals(attribute_name, "fill-opacity")) {
                        float opacity = svg__read_single_number(value);
                        state->fill_opacity = opacity < 0 ? 0 : opacity > 1 ? 1 : opacity;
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
                _Bool view_box_is_size = !has_view_box || (svg__absolute(view_box[0]) < 1e-6f && svg__absolute(view_box[1]) < 1e-6f && svg__absolute(view_box[2] - width) < 1e-6f && svg__absolute(view_box[3] - height) < 1e-6f);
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
                _Bool has_stop_room = svg->image.stop_count < svg->memory.stop_capacity;
                if (!has_stop_room) svg->image.error = svg_Error_OUT_OF_MEMORY;
                if (has_stop_room) {
                    float clamped_offset = offset < 0 ? 0 : offset > 1 ? 1 : offset;
                    svg->image.stops[svg->image.stop_count] = (svg_Gradient_Stop){ .offset = clamped_offset, .color = stop_color };
                    svg->image.stop_count += 1;
                    definition->stop_count += 1;
                }
            }

            _Bool draws_shape = (is_path || is_rectangle) && svg->image.error == svg_Error_OK;
            if (draws_shape) {
                unsigned first_contour = svg->image.contour_count;
                unsigned first_point = svg->image.point_count;
                svg->shape_left = svg->shape_top = 1e30f;
                svg->shape_right = svg->shape_bottom = -1e30f;
                svg->has_open_contour = 0;
                svg->current_point = (svg_Point){0};

                if (is_path) svg__read_path(svg, path_data);
                if (is_rectangle && width > 0 && height > 0) svg__rectangle(svg, x, y, width, height, rx);

                for (unsigned i = first_point; i < svg->image.point_count; i += 1) svg->image.points[i] = svg__matrix_apply(state->transform, svg->image.points[i]);

                _Bool has_contours = svg->image.contour_count > first_contour;
                _Bool has_shape_room = svg->image.shape_count < svg->memory.shape_capacity;
                _Bool has_gradient_room = svg->image.gradient_count < svg->memory.gradient_capacity;
                _Bool is_gradient_fill = state->fill.kind == svg_Paint_Kind_GRADIENT;
                _Bool fits = has_shape_room && (!is_gradient_fill || has_gradient_room);
                if (has_contours && !fits) svg->image.error = svg_Error_OUT_OF_MEMORY;
                if (has_contours && fits) {
                    svg_Paint fill = { .kind = state->fill.kind, .color = state->fill.color };

                    const svg__Gradient_Definition *definition = 0;
                    for (unsigned i = 0; is_gradient_fill && i < svg->gradient_definition_count; i += 1) {
                        svg_String candidate = svg->gradient_definitions[i].id;
                        long long length = candidate.end - candidate.start;
                        _Bool equal = length == state->fill.gradient_id.end - state->fill.gradient_id.start;
                        for (long long c = 0; equal && c < length; c += 1) equal = candidate.start[c] == state->fill.gradient_id.start[c];
                        if (equal) definition = &svg->gradient_definitions[i];
                    }
                    if (is_gradient_fill && (definition == 0 || definition->stop_count < 2)) SVG_ASSERT(0 && "TODO(felix)");
                    if (is_gradient_fill && definition == 0) fill.kind = svg_Paint_Kind_NONE;

                    if (definition != 0) {
                        float shape_width = svg->shape_right - svg->shape_left;
                        float shape_height = svg->shape_bottom - svg->shape_top;
                        float image_from_shape_fraction[6] = { shape_width, 0, 0, shape_height, svg->shape_left, svg->shape_top };
                        float dx = definition->x2 - definition->x1;
                        float dy = definition->y2 - definition->y1;
                        float axis[6] = { dx, dy, -dy, dx, definition->x1, definition->y1 };
                        float unit_to_image[6] = {0};
                        svg__matrix_multiply(unit_to_image, state->transform, image_from_shape_fraction);
                        svg__matrix_multiply(unit_to_image, unit_to_image, axis);

                        svg_Gradient gradient = { .first_stop = definition->first_stop, .stop_count = definition->stop_count };
                        _Bool is_invertible = svg__matrix_invert(gradient.gradient_from_image, unit_to_image);
                        if (!is_invertible) SVG_ASSERT(0 && "TODO(felix)");
                        svg->image.gradients[svg->image.gradient_count] = gradient;
                        fill.gradient = svg->image.gradient_count;
                        svg->image.gradient_count += 1;
                    }

                    svg->image.shapes[svg->image.shape_count] = (svg_Shape){
                        .first_contour = first_contour,
                        .contour_count = svg->image.contour_count - first_contour,
                        .fill = fill,
                        .fill_opacity = state->fill_opacity,
                    };
                    svg->image.shape_count += 1;
                }
            }

            if (is_self_closing) svg->depth -= 1;
        }

        svg__skip_whitespace(&rest);
    }

    if (svg->depth != 0 && svg->image.error == svg_Error_OK) svg->image.error = svg_Error_UNBALANCED_ELEMENTS;
    return svg->image;
}


#endif // SVG_IMPLEMENTATION
