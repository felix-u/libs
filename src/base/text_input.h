// https://github.com/felix-u 2026-12-23
// Public domain. NO WARRANTY - use at your own risk.

#if !defined(TEXT_INPUT_H)
#define TEXT_INPUT_H


#if !defined(TEXT_INPUT_FUNCTION)
    #define TEXT_INPUT_FUNCTION
#endif

typedef struct {
    const char *data;
    unsigned long long count;
} text_input_Span;

typedef unsigned char text_input_Flags;
enum {
    text_input_Flag_WORD_STOPS_AT_UNDERSCORE = 1 << 0,
};

typedef struct {
    const text_input_Span *spans;
    unsigned span_count;
    unsigned long long first_offset;
    unsigned long long total_count;
    unsigned long long capacity;
    text_input_Flags flags;
} text_input_Text;

typedef unsigned char text_input_Granularity;
enum {
    text_input_Granularity_CHARACTER = 0,
    text_input_Granularity_WORD,
    text_input_Granularity_LINE,
};

typedef struct {
    unsigned long long head;
    unsigned long long tail;
    unsigned long long click_start;
    unsigned long long click_end;
    text_input_Granularity click_granularity;
    _Bool caret_x_for_vertical_moves_is_known;
    float caret_x_for_vertical_moves;
} text_input_State;

typedef unsigned char text_input_Command_Kind;
enum {
    text_input_Command_Kind_NONE = 0,
    text_input_Command_Kind_MOVE,
    text_input_Command_Kind_SELECT,
    text_input_Command_Kind_DELETE,
    text_input_Command_Kind_INSERT,
    text_input_Command_Kind_SELECT_ALL,
    text_input_Command_Kind_COPY,
    text_input_Command_Kind_CUT,
    text_input_Command_Kind_CLICK,
    text_input_Command_Kind_DRAG,
};

typedef unsigned char text_input_Movement;
enum {
    text_input_Movement_LEFT = 0,
    text_input_Movement_RIGHT,
    text_input_Movement_WORD_START_PREVIOUS,
    text_input_Movement_WORD_END_NEXT,
    text_input_Movement_LINE_START,
    text_input_Movement_LINE_END,
    text_input_Movement_START,
    text_input_Movement_END,
    text_input_Movement_OFFSET,
    text_input_Movement_OFFSET_VERTICAL,
};

typedef struct {
    text_input_Command_Kind kind;
    text_input_Movement movement;
    unsigned char click_count;
    _Bool extends_selection;
    unsigned long long offset;
    const char *insert;
    unsigned long long insert_count;
} text_input_Command;

typedef struct {
    text_input_State state;
    _Bool has_edit;
    unsigned long long edit_start;
    unsigned long long edit_end;
    const char *insert;
    unsigned long long insert_count;
    _Bool has_copy;
    unsigned long long copy_start;
    unsigned long long copy_end;
    _Bool needs_more_text;
} text_input_Result;

TEXT_INPUT_FUNCTION unsigned long long text_input_buffer_edit(char *buffer, unsigned long long count, text_input_Result result);
TEXT_INPUT_FUNCTION text_input_Result  text_input_command(text_input_State state, text_input_Text text, text_input_Command command);
TEXT_INPUT_FUNCTION unsigned long long text_input_offset_from_movement(text_input_Text text, unsigned long long offset, text_input_Movement movement);


#endif // TEXT_INPUT_H


#if defined(TEXT_INPUT_IMPLEMENTATION)


typedef unsigned char text_input__Class;
enum {
    text_input__Class_NONE = 0,
    text_input__Class_SPACE,
    text_input__Class_PUNCTUATION,
    text_input__Class_WORD,
    text_input__Class_IDEOGRAPH,
};

typedef struct {
    unsigned codepoint;
    unsigned long long start;
    unsigned long long end;
} text_input__Codepoint;

static unsigned long long text_input__window_end(const text_input_Text *text) {
    unsigned long long end = text->first_offset;
    for (unsigned i = 0; i < text->span_count; i += 1) end += text->spans[i].count;
    if (end > text->total_count) end = text->total_count;
    return end;
}

static int text_input__byte(const text_input_Text *text, unsigned long long offset) {
    int byte = -1;
    unsigned long long span_start = text->first_offset;
    for (unsigned i = 0; i < text->span_count && byte < 0 && offset >= span_start; i += 1) {
        unsigned long long span_end = span_start + text->spans[i].count;
        if (offset < span_end) byte = (unsigned char)text->spans[i].data[offset - span_start];
        span_start = span_end;
    }
    return byte;
}

static text_input__Codepoint text_input__codepoint_at(const text_input_Text *text, unsigned long long offset) {
    text_input__Codepoint result = { .codepoint = 0xfffd, .start = offset, .end = offset + 1 };

    int lead = text_input__byte(text, offset);
    unsigned length = 1;
    unsigned codepoint = (unsigned)lead;
    if (lead >= 0xf0 && lead < 0xf8) {
        length = 4;
        codepoint = (unsigned)lead & 0x07;
    } else if (lead >= 0xe0) {
        length = 3;
        codepoint = (unsigned)lead & 0x0f;
    } else if (lead >= 0xc0) {
        length = 2;
        codepoint = (unsigned)lead & 0x1f;
    }

    _Bool is_valid = lead >= 0 && (lead < 0x80 || lead >= 0xc0) && lead < 0xf8;
    for (unsigned i = 1; i < length && is_valid; i += 1) {
        int continuation = text_input__byte(text, offset + i);
        is_valid = continuation >= 0 && (continuation & 0xc0) == 0x80;
        codepoint = (codepoint << 6) | ((unsigned)continuation & 0x3f);
    }

    if (is_valid) {
        result.codepoint = codepoint;
        result.end = offset + length;
    }
    return result;
}

static text_input__Codepoint text_input__codepoint_before(const text_input_Text *text, unsigned long long offset) {
    unsigned long long start = offset - 1;
    for (unsigned i = 0; i < 3 && start > 0 && (text_input__byte(text, start) & 0xc0) == 0x80; i += 1) start -= 1;

    text_input__Codepoint result = text_input__codepoint_at(text, start);
    _Bool decodes_to_offset = result.end == offset;
    if (!decodes_to_offset) result = (text_input__Codepoint){ .codepoint = 0xfffd, .start = offset - 1, .end = offset };

    return result;
}

static _Bool text_input__is_regional_indicator(unsigned codepoint) {
    return codepoint >= 0x1f1e6 && codepoint <= 0x1f1ff;
}

static _Bool text_input__is_zero_width_joiner(unsigned codepoint) {
    return codepoint == 0x200d;
}

static _Bool text_input__extends_cluster(unsigned codepoint) {
    _Bool extends = 0;
    extends = extends || (codepoint >=  0x0300 && codepoint <=  0x036f);
    extends = extends || (codepoint >=  0x0483 && codepoint <=  0x0489);
    extends = extends || (codepoint >=  0x0591 && codepoint <=  0x05bd);
    extends = extends || (codepoint >=  0x0610 && codepoint <=  0x061a);
    extends = extends || (codepoint >=  0x064b && codepoint <=  0x065f);
    extends = extends || (codepoint >=  0x0900 && codepoint <=  0x0903);
    extends = extends || (codepoint >=  0x093a && codepoint <=  0x094f);
    extends = extends || (codepoint >=  0x1ab0 && codepoint <=  0x1aff);
    extends = extends || (codepoint >=  0x1dc0 && codepoint <=  0x1dff);
    extends = extends || (codepoint >=  0x200c && codepoint <=  0x200d);
    extends = extends || (codepoint >=  0x20d0 && codepoint <=  0x20ff);
    extends = extends || (codepoint >=  0x3099 && codepoint <=  0x309a);
    extends = extends || (codepoint >=  0xfe00 && codepoint <=  0xfe0f);
    extends = extends || (codepoint >=  0xfe20 && codepoint <=  0xfe2f);
    extends = extends || (codepoint >= 0x1f3fb && codepoint <= 0x1f3ff);
    extends = extends || (codepoint >= 0xe0020 && codepoint <= 0xe007f);
    extends = extends || (codepoint >= 0xe0100 && codepoint <= 0xe01ef);
    return extends;
}

// TODO(felix): Full UAX #29 grapheme cluster boundaries from the Unicode tables. These two functions approximate them with combining marks, variation selectors, emoji modifiers, tags, zero width joiner sequences, regional indicator pairs and CR LF.
static unsigned long long text_input__cluster_next(const text_input_Text *text, unsigned long long offset, unsigned long long window_end) {
    text_input__Codepoint current = text_input__codepoint_at(text, offset);
    unsigned long long end = current.end;
    _Bool is_crlf = current.codepoint == '\r' && end < window_end && text_input__byte(text, end) == '\n';
    if (is_crlf) end += 1;

    _Bool pairs_regional_indicator = text_input__is_regional_indicator(current.codepoint);
    _Bool after_joiner = 0;
    _Bool extends = !is_crlf && current.codepoint != '\n';
    while (extends && end < window_end) {
        text_input__Codepoint next = text_input__codepoint_at(text, end);
        _Bool joins = text_input__extends_cluster(next.codepoint) || after_joiner;
        _Bool completes_pair = pairs_regional_indicator && text_input__is_regional_indicator(next.codepoint);

        extends = joins || completes_pair;
        if (extends) {
            after_joiner = text_input__is_zero_width_joiner(next.codepoint);
            pairs_regional_indicator = 0;
            end = next.end;
        }
    }

    return end;
}

static unsigned long long text_input__cluster_previous(const text_input_Text *text, unsigned long long offset, unsigned long long window_start) {
    text_input__Codepoint current = text_input__codepoint_before(text, offset);
    unsigned long long start = current.start;
    _Bool is_crlf = current.codepoint == '\n' && start > window_start && text_input__byte(text, start - 1) == '\r';
    if (is_crlf) start -= 1;

    _Bool keeps_going = !is_crlf;
    while (keeps_going && start > window_start) {
        text_input__Codepoint before = text_input__codepoint_before(text, start);
        _Bool current_extends = text_input__extends_cluster(current.codepoint);
        _Bool before_is_joiner = text_input__is_zero_width_joiner(before.codepoint);

        keeps_going = current_extends || before_is_joiner;
        if (keeps_going) {
            start = before.start;
            current = before;
        }
    }

    if (text_input__is_regional_indicator(current.codepoint)) {
        unsigned long long run_start = start;
        unsigned run_count = 0;

        _Bool in_run = 1;
        while (in_run && run_start > window_start) {
            text_input__Codepoint before = text_input__codepoint_before(text, run_start);

            in_run = text_input__is_regional_indicator(before.codepoint);
            if (in_run) {
                run_count += 1;
                run_start = before.start;
            }
        }

        _Bool is_second_of_pair = run_count % 2 == 1;
        if (is_second_of_pair) start = text_input__codepoint_before(text, start).start;
    }

    return start;
}

// TODO(felix): Word boundaries for scripts without spaces: UAX #29 word rules, with a dictionary for Chinese, Japanese and Thai.
static text_input__Class text_input__class(unsigned codepoint, text_input_Flags flags) {
    text_input__Class class = text_input__Class_WORD;

    _Bool is_space = codepoint <= ' ' || codepoint == 0x7f || codepoint == 0xa0 || codepoint == 0x1680 || (codepoint >= 0x2000 && codepoint <= 0x200a);
    is_space = is_space || codepoint == 0x2028 || codepoint == 0x2029 || codepoint == 0x202f || codepoint == 0x205f || codepoint == 0x3000;

    _Bool is_ascii_punctuation =
        (codepoint >= '!' && codepoint <= '/') ||
        (codepoint >= ':' && codepoint <= '@') ||
        (codepoint >= '[' && codepoint <= '^') ||
        codepoint == '`' ||
        (codepoint >= '{' && codepoint <= '~');
    _Bool stops_at_underscore = !!(flags & text_input_Flag_WORD_STOPS_AT_UNDERSCORE);

    _Bool is_punctuation = is_ascii_punctuation || (codepoint == '_' && stops_at_underscore);
    is_punctuation = is_punctuation || (codepoint >= 0xa1 && codepoint <= 0xbf && codepoint != 0xaa && codepoint != 0xb5 && codepoint != 0xba);
    is_punctuation = is_punctuation || codepoint == 0xd7 || codepoint == 0xf7;
    is_punctuation = is_punctuation || (codepoint >= 0x2010 && codepoint <= 0x2027) || (codepoint >= 0x2030 && codepoint <= 0x205e);
    is_punctuation = is_punctuation || (codepoint >= 0x2190 && codepoint <= 0x23ff);
    is_punctuation = is_punctuation || (codepoint >= 0x3001 && codepoint <= 0x303f);
    is_punctuation = is_punctuation || (codepoint >= 0xff01 && codepoint <= 0xff0f) || (codepoint >= 0xff1a && codepoint <= 0xff20);
    is_punctuation = is_punctuation || (codepoint >= 0xff3b && codepoint <= 0xff40) || (codepoint >= 0xff5b && codepoint <= 0xff65);

    _Bool is_ideograph = (codepoint >= 0x3400 && codepoint <= 0x4dbf) || (codepoint >= 0x4e00 && codepoint <= 0x9fff) || (codepoint >= 0xf900 && codepoint <= 0xfaff);
    is_ideograph = is_ideograph || (codepoint >= 0x20000 && codepoint <= 0x2fa1f) || (codepoint >= 0x30000 && codepoint <= 0x323af);
    if (is_ideograph) class = text_input__Class_IDEOGRAPH;
    if (is_punctuation) class = text_input__Class_PUNCTUATION;
    if (is_space) class = text_input__Class_SPACE;

    return class;
}

static unsigned long long text_input__clamp(unsigned long long offset, unsigned long long start, unsigned long long end) {
    unsigned long long clamped = offset < start ? start : (offset > end ? end : offset);
    return clamped;
}

static unsigned long long text_input__run_start(const text_input_Text *text, unsigned long long offset, unsigned long long window_start, text_input__Class class) {
    unsigned long long start = offset;
    _Bool in_run = 1;
    while (in_run && start > window_start) {
        text_input__Codepoint before = text_input__codepoint_before(text, start);
        in_run = text_input__class(before.codepoint, text->flags) == class || text_input__extends_cluster(before.codepoint);
        if (in_run) start = before.start;
    }
    return start;
}

static unsigned long long text_input__run_end(const text_input_Text *text, unsigned long long offset, unsigned long long window_end, text_input__Class class) {
    unsigned long long end = offset;

    _Bool in_run = 1;
    while (in_run && end < window_end) {
        text_input__Codepoint next = text_input__codepoint_at(text, end);
        in_run = text_input__class(next.codepoint, text->flags) == class || text_input__extends_cluster(next.codepoint);
        if (in_run) end = next.end;
    }

    return end;
}

static unsigned long long text_input__line_start(const text_input_Text *text, unsigned long long offset, unsigned long long window_start) {
    unsigned long long start = offset;
    while (start > window_start && text_input__byte(text, start - 1) != '\n') start -= 1;
    return start;
}

static unsigned long long text_input__line_end(const text_input_Text *text, unsigned long long offset, unsigned long long window_end) {
    unsigned long long end = offset;
    while (end < window_end && text_input__byte(text, end) != '\n') end += 1;
    _Bool ends_with_crlf = end > offset && end < window_end && text_input__byte(text, end - 1) == '\r';
    if (ends_with_crlf) end -= 1;
    return end;
}

TEXT_INPUT_FUNCTION unsigned long long text_input_offset_from_movement(text_input_Text text, unsigned long long offset, text_input_Movement movement) {
    unsigned long long window_start = text.first_offset < text.total_count ? text.first_offset : text.total_count;
    unsigned long long window_end = text_input__window_end(&text);
    unsigned long long from = text_input__clamp(offset, window_start, window_end);
    unsigned long long target = from;

    switch (movement) {
        case text_input_Movement_LEFT: {
            if (from > window_start) target = text_input__cluster_previous(&text, from, window_start);
        } break;
        case text_input_Movement_RIGHT: {
            if (from < window_end) target = text_input__cluster_next(&text, from, window_end);
        } break;
        case text_input_Movement_WORD_START_PREVIOUS: {
            unsigned long long after_space = text_input__run_start(&text, from, window_start, text_input__Class_SPACE);
            text_input__Class class = text_input__Class_NONE;
            unsigned long long previous_cluster_start = after_space;
            if (after_space > window_start) {
                previous_cluster_start = text_input__cluster_previous(&text, after_space, window_start);
                class = text_input__class(text_input__codepoint_at(&text, previous_cluster_start).codepoint, text.flags);
            }
            target = after_space;
            if (class == text_input__Class_IDEOGRAPH) target = previous_cluster_start;
            else if (class != text_input__Class_NONE) target = text_input__run_start(&text, after_space, window_start, class);
        } break;
        case text_input_Movement_WORD_END_NEXT: {
            unsigned long long after_space = text_input__run_end(&text, from, window_end, text_input__Class_SPACE);
            text_input__Class class = text_input__Class_NONE;
            if (after_space < window_end) class = text_input__class(text_input__codepoint_at(&text, after_space).codepoint, text.flags);
            target = after_space;
            if (class == text_input__Class_IDEOGRAPH) target = text_input__cluster_next(&text, after_space, window_end);
            else if (class != text_input__Class_NONE) target = text_input__run_end(&text, after_space, window_end, class);
        } break;
        case text_input_Movement_LINE_START: target = text_input__line_start(&text, from, window_start); break;
        case text_input_Movement_LINE_END: target = text_input__line_end(&text, from, window_end); break;
        case text_input_Movement_START: target = 0; break;
        case text_input_Movement_END: target = text.total_count; break;
        case text_input_Movement_OFFSET: case text_input_Movement_OFFSET_VERTICAL: target = offset > text.total_count ? text.total_count : offset; break;
        default: break;
    }

    return target;
}

static void text_input__granular_range(const text_input_Text *text, unsigned long long offset, text_input_Granularity granularity, unsigned long long range[2]) {
    unsigned long long window_start = text->first_offset < text->total_count ? text->first_offset : text->total_count;
    unsigned long long window_end = text_input__window_end(text);
    unsigned long long at = text_input__clamp(offset, window_start, window_end);
    range[0] = at;
    range[1] = at;

    switch (granularity) {
        case text_input_Granularity_WORD: {
            _Bool has_next = at < window_end;
            _Bool next_is_newline = has_next && text_input__byte(text, at) == '\n';
            _Bool uses_previous = (!has_next || next_is_newline) && at > window_start;
            text_input__Codepoint codepoint = uses_previous ? text_input__codepoint_before(text, at) : text_input__codepoint_at(text, at);
            _Bool has_codepoint = has_next || uses_previous;
            if (has_codepoint) {
                text_input__Class class = text_input__class(codepoint.codepoint, text->flags);
                if (class == text_input__Class_IDEOGRAPH) {
                    range[0] = codepoint.start;
                    range[1] = text_input__cluster_next(text, codepoint.start, window_end);
                } else {
                    range[0] = text_input__run_start(text, codepoint.start, window_start, class);
                    range[1] = text_input__run_end(text, codepoint.start, window_end, class);
                }
            }
        } break;
        case text_input_Granularity_LINE: {
            range[0] = text_input__line_start(text, at, window_start);
            unsigned long long line_end = at;
            while (line_end < window_end && text_input__byte(text, line_end) != '\n') line_end += 1;
            range[1] = line_end < window_end ? line_end + 1 : line_end;
        } break;
        default: break;
    }
}

TEXT_INPUT_FUNCTION text_input_Result text_input_command(text_input_State state, text_input_Text text, text_input_Command command) {
    text_input_Result result = { .state = state };
    unsigned long long total = text.total_count;
    state.head = state.head > total ? total : state.head;
    state.tail = state.tail > total ? total : state.tail;
    unsigned long long selection_start = state.head < state.tail ? state.head : state.tail;
    unsigned long long selection_end = state.head < state.tail ? state.tail : state.head;
    _Bool has_selection = selection_start != selection_end;
    text_input_State next = state;
    _Bool moves_to_given_offset = command.movement == text_input_Movement_OFFSET || command.movement == text_input_Movement_OFFSET_VERTICAL;
    unsigned long long movement_from = moves_to_given_offset ? command.offset : state.head;
    unsigned long long movement_target = text_input_offset_from_movement(text, movement_from, command.movement);

    _Bool deletes_range = 0;
    unsigned long long delete_start = selection_start;
    unsigned long long delete_end = selection_end;
    switch (command.kind) {
        case text_input_Command_Kind_MOVE: {
            _Bool collapses_left = has_selection && command.movement == text_input_Movement_LEFT;
            _Bool collapses_right = has_selection && command.movement == text_input_Movement_RIGHT;
            unsigned long long target = movement_target;
            if (collapses_left) target = selection_start;
            if (collapses_right) target = selection_end;
            next.head = target;
            next.tail = target;
        } break;
        case text_input_Command_Kind_SELECT: {
            next.head = movement_target;
        } break;
        case text_input_Command_Kind_DELETE: {
            unsigned long long target = movement_target;
            if (!has_selection) {
                delete_start = target < state.head ? target : state.head;
                delete_end = target < state.head ? state.head : target;
            }
            deletes_range = delete_start != delete_end;
        } break;
        case text_input_Command_Kind_INSERT: {
            unsigned long long kept = total - (selection_end - selection_start);
            unsigned long long available = text.capacity == 0 ? command.insert_count : (text.capacity > kept ? text.capacity - kept : 0);
            unsigned long long insert_count = command.insert_count < available ? command.insert_count : available;
            _Bool splits_codepoint = insert_count < command.insert_count;
            while (splits_codepoint && insert_count > 0 && ((unsigned char)command.insert[insert_count] & 0xc0) == 0x80) insert_count -= 1;
            _Bool changes_text = has_selection || insert_count > 0;
            if (changes_text) {
                result.has_edit = 1;
                result.edit_start = selection_start;
                result.edit_end = selection_end;
                result.insert = command.insert;
                result.insert_count = insert_count;
                next.head = selection_start + insert_count;
                next.tail = next.head;
            }
        } break;
        case text_input_Command_Kind_SELECT_ALL: {
            next.tail = 0;
            next.head = total;
        } break;
        case text_input_Command_Kind_COPY: case text_input_Command_Kind_CUT: {
            result.has_copy = has_selection;
            result.copy_start = selection_start;
            result.copy_end = selection_end;
            deletes_range = command.kind == text_input_Command_Kind_CUT && has_selection;
        } break;
        case text_input_Command_Kind_CLICK: {
            unsigned char click_count = command.click_count == 0 ? 1 : command.click_count;
            text_input_Granularity granularity = (text_input_Granularity)(click_count >= 3 ? text_input_Granularity_LINE : click_count - 1);
            unsigned long long range[2] = {0};
            text_input__granular_range(&text, command.offset, granularity, range);
            next.click_granularity = granularity;
            if (command.extends_selection) {
                next.click_start = state.tail;
                next.click_end = state.tail;
                next.head = range[1] > state.tail ? range[1] : range[0];
            } else {
                next.click_start = range[0];
                next.click_end = range[1];
                next.tail = range[0];
                next.head = range[1];
            }
        } break;
        case text_input_Command_Kind_DRAG: {
            unsigned long long range[2] = {0};
            text_input__granular_range(&text, command.offset, state.click_granularity, range);
            _Bool is_before_click = range[0] < state.click_start;
            next.tail = is_before_click ? state.click_end : state.click_start;
            next.head = is_before_click ? range[0] : (range[1] > state.click_end ? range[1] : state.click_end);
        } break;
        default: break;
    }

    if (deletes_range) {
        result.has_edit = 1;
        result.edit_start = delete_start;
        result.edit_end = delete_end;
        next.head = delete_start;
        next.tail = delete_start;
    }

    _Bool keeps_caret_x_for_vertical_moves =
        command.movement == text_input_Movement_OFFSET_VERTICAL &&
        (command.kind == text_input_Command_Kind_MOVE || command.kind == text_input_Command_Kind_SELECT);
    if (!keeps_caret_x_for_vertical_moves) next.caret_x_for_vertical_moves_is_known = 0;

    unsigned long long window_start = text.first_offset;
    unsigned long long window_end = text_input__window_end(&text);
    _Bool head_at_window_start = next.head == window_start && window_start > 0;
    _Bool head_at_window_end = next.head == window_end && window_end < total;
    result.needs_more_text = head_at_window_start || head_at_window_end;
    result.state = next;
    return result;
}

TEXT_INPUT_FUNCTION unsigned long long text_input_buffer_edit(char *buffer, unsigned long long count, text_input_Result result) {
    unsigned long long new_count = count;

    if (result.has_edit) {
        unsigned long long removed = result.edit_end - result.edit_start;
        unsigned long long tail_count = count - result.edit_end;
        char *tail_from = buffer + result.edit_end;
        char *tail_to = buffer + result.edit_start + result.insert_count;
        if (tail_to > tail_from) for (unsigned long long i = tail_count; i > 0; i -= 1) tail_to[i - 1] = tail_from[i - 1];
        if (tail_to < tail_from) for (unsigned long long i = 0; i < tail_count; i += 1) tail_to[i] = tail_from[i];
        for (unsigned long long i = 0; i < result.insert_count; i += 1) buffer[result.edit_start + i] = result.insert[i];
        new_count = count - removed + result.insert_count;
    }
    
    return new_count;
}


#endif // TEXT_INPUT_IMPLEMENTATION
