export async function start(container) {
    const canvas = document.createElement("canvas");
    canvas.style.display = "block";
    canvas.style.width = "100%";
    canvas.style.height = "100%";
    canvas.style.outline = "none";
    canvas.tabIndex = 0;
    container.append(canvas);

    const text_input = document.createElement("textarea");
    text_input.autocomplete = "off";
    text_input.spellcheck = false;
    text_input.setAttribute("autocorrect", "off");
    text_input.setAttribute("autocapitalize", "off");
    text_input.tabIndex = -1;
    text_input.style.cssText = "position: fixed; left: 0; top: 0; width: 1px; height: 1px; margin: 0; padding: 0; border: 0; outline: none; resize: none; overflow: hidden; white-space: pre; opacity: 0; pointer-events: none;";
    container.append(text_input);
    let text_input_is_active = false;

    const gl = canvas.getContext("webgl2", { alpha: false, antialias: false, depth: true, stencil: true });
    if (gl === null) {
        container.textContent = "This program needs WebGL2, which is not available in this browser.";
        return;
    }
    gl.getExtension("EXT_color_buffer_float");

    let wasm = null;
    const memory_u8 = () => new Uint8Array(wasm.instance.exports.memory.buffer);
    const memory_i32 = () => new Int32Array(wasm.instance.exports.memory.buffer);
    const memory_u32 = () => new Uint32Array(wasm.instance.exports.memory.buffer);
    const read_string = (pointer, count) => new TextDecoder().decode(memory_u8().subarray(pointer, pointer + count));
    const read_cstring = pointer => {
        const bytes = memory_u8();
        let end = pointer;
        while (bytes[end] != 0) end += 1;
        return read_string(pointer, end - pointer);
    };

    const gl_objects = [null];
    const gl_uniform_locations = [null];
    const gl_object_add = object => {
        gl_objects.push(object);
        return gl_objects.length - 1;
    };
    const gl_generate = (count, pointer, create) => {
        const ids = memory_i32();
        for (let i = 0; i < count; i += 1) ids[(pointer >> 2) + i] = gl_object_add(create());
    };
    const gl_delete = (count, pointer, destroy) => {
        const ids = memory_i32();
        for (let i = 0; i < count; i += 1) {
            const id = ids[(pointer >> 2) + i];
            destroy(gl_objects[id]);
            gl_objects[id] = null;
        }
    };
    const gl_delete_one = (id, destroy) => {
        destroy(gl_objects[id]);
        gl_objects[id] = null;
    };
    const GL_FLOAT = 0x1406;
    const GL_HALF_FLOAT = 0x140B;
    const GL_UNSIGNED_SHORT = 0x1403;
    const GL_INFO_LOG_LENGTH = 0x8B84;
    const gl_pixel_view = type => {
        const buffer = wasm.instance.exports.memory.buffer;
        let view = new Uint8Array(buffer);
        if (type == GL_HALF_FLOAT || type == GL_UNSIGNED_SHORT) view = new Uint16Array(buffer);
        if (type == GL_FLOAT) view = new Float32Array(buffer);
        return view;
    };
    const gl_pixel_offset = (type, pointer) => pointer / gl_pixel_view(type).BYTES_PER_ELEMENT;
    const gl_integer_from_parameter = value => {
        let integer = value;
        if (value === true) integer = 1;
        if (value === false) integer = 0;
        return integer;
    };
    const gl_write_info_log = (log, capacity, length_pointer, log_pointer) => {
        const bytes = new TextEncoder().encode(log ?? "");
        const count = Math.max(0, Math.min(bytes.length, capacity - 1));
        const memory = memory_u8();
        memory.set(bytes.subarray(0, count), log_pointer);
        memory[log_pointer + count] = 0;
        if (length_pointer != 0) memory_i32()[length_pointer >> 2] = count;
    };

    const gl_imports = {
        glActiveTexture: texture => gl.activeTexture(texture),
        glAttachShader: (program, shader) => gl.attachShader(gl_objects[program], gl_objects[shader]),
        glBindBuffer: (target, buffer) => gl.bindBuffer(target, gl_objects[buffer]),
        glBindBufferRange: (target, index, buffer, offset, size) => gl.bindBufferRange(target, index, gl_objects[buffer], offset, size),
        glBindFramebuffer: (target, framebuffer) => gl.bindFramebuffer(target, gl_objects[framebuffer]),
        glBindRenderbuffer: (target, renderbuffer) => gl.bindRenderbuffer(target, gl_objects[renderbuffer]),
        glBindTexture: (target, texture) => gl.bindTexture(target, gl_objects[texture]),
        glBlitFramebuffer: (source_x0, source_y0, source_x1, source_y1, destination_x0, destination_y0, destination_x1, destination_y1, mask, filter) => gl.blitFramebuffer(source_x0, source_y0, source_x1, source_y1, destination_x0, destination_y0, destination_x1, destination_y1, mask, filter),
        glBindVertexArray: array => gl.bindVertexArray(gl_objects[array]),
        glBlendFunc: (source, destination) => gl.blendFunc(source, destination),
        glBufferData: (target, size, data, usage) => {
            if (data == 0) gl.bufferData(target, size, usage);
            else gl.bufferData(target, memory_u8(), usage, data, size);
        },
        glCheckFramebufferStatus: target => gl.checkFramebufferStatus(target),
        glClear: mask => gl.clear(mask),
        glClearColor: (red, green, blue, alpha) => gl.clearColor(red, green, blue, alpha),
        glCompileShader: shader => gl.compileShader(gl_objects[shader]),
        glCreateProgram: () => gl_object_add(gl.createProgram()),
        glCreateShader: type => gl_object_add(gl.createShader(type)),
        glCullFace: mode => gl.cullFace(mode),
        glDebugMessageCallbackKHR: () => {},
        glDeleteBuffers: (count, pointer) => gl_delete(count, pointer, object => gl.deleteBuffer(object)),
        glDeleteFramebuffers: (count, pointer) => gl_delete(count, pointer, object => gl.deleteFramebuffer(object)),
        glDeleteProgram: program => gl_delete_one(program, object => gl.deleteProgram(object)),
        glDeleteRenderbuffers: (count, pointer) => gl_delete(count, pointer, object => gl.deleteRenderbuffer(object)),
        glDeleteShader: shader => gl_delete_one(shader, object => gl.deleteShader(object)),
        glDeleteTextures: (count, pointer) => gl_delete(count, pointer, object => gl.deleteTexture(object)),
        glDepthFunc: function_ => gl.depthFunc(function_),
        glDepthMask: flag => gl.depthMask(flag != 0),
        glDisable: capability => gl.disable(capability),
        glDisableVertexAttribArray: index => gl.disableVertexAttribArray(index),
        glDrawArraysInstanced: (mode, first, count, instance_count) => gl.drawArraysInstanced(mode, first, count, instance_count),
        glDrawElementsInstanced: (mode, count, type, offset, instance_count) => gl.drawElementsInstanced(mode, count, type, offset, instance_count),
        glEnable: capability => gl.enable(capability),
        glEnableVertexAttribArray: index => gl.enableVertexAttribArray(index),
        glFramebufferRenderbuffer: (target, attachment, renderbuffer_target, renderbuffer) => gl.framebufferRenderbuffer(target, attachment, renderbuffer_target, gl_objects[renderbuffer]),
        glFramebufferTexture2D: (target, attachment, texture_target, texture, level) => gl.framebufferTexture2D(target, attachment, texture_target, gl_objects[texture], level),
        glGenBuffers: (count, pointer) => gl_generate(count, pointer, () => gl.createBuffer()),
        glGenFramebuffers: (count, pointer) => gl_generate(count, pointer, () => gl.createFramebuffer()),
        glGenRenderbuffers: (count, pointer) => gl_generate(count, pointer, () => gl.createRenderbuffer()),
        glGenTextures: (count, pointer) => gl_generate(count, pointer, () => gl.createTexture()),
        glGenVertexArrays: (count, pointer) => gl_generate(count, pointer, () => gl.createVertexArray()),
        glGenerateMipmap: target => gl.generateMipmap(target),
        glGetActiveUniformBlockiv: (program, index, name, pointer) => {
            memory_i32()[pointer >> 2] = gl_integer_from_parameter(gl.getActiveUniformBlockParameter(gl_objects[program], index, name));
        },
        glGetIntegerv: (name, pointer) => {
            memory_i32()[pointer >> 2] = gl_integer_from_parameter(gl.getParameter(name));
        },
        glGetProgramInfoLog: (program, capacity, length_pointer, log_pointer) => gl_write_info_log(gl.getProgramInfoLog(gl_objects[program]), capacity, length_pointer, log_pointer),
        glGetProgramiv: (program, name, pointer) => {
            let value = 0;
            if (name == GL_INFO_LOG_LENGTH) value = (gl.getProgramInfoLog(gl_objects[program]) ?? "").length + 1;
            else value = gl.getProgramParameter(gl_objects[program], name);
            memory_i32()[pointer >> 2] = gl_integer_from_parameter(value);
        },
        glGetShaderInfoLog: (shader, capacity, length_pointer, log_pointer) => gl_write_info_log(gl.getShaderInfoLog(gl_objects[shader]), capacity, length_pointer, log_pointer),
        glGetShaderiv: (shader, name, pointer) => {
            let value = 0;
            if (name == GL_INFO_LOG_LENGTH) value = (gl.getShaderInfoLog(gl_objects[shader]) ?? "").length + 1;
            else value = gl.getShaderParameter(gl_objects[shader], name);
            memory_i32()[pointer >> 2] = gl_integer_from_parameter(value);
        },
        glGetUniformBlockIndex: (program, name) => gl.getUniformBlockIndex(gl_objects[program], read_cstring(name)),
        glGetUniformLocation: (program, name) => {
            const location = gl.getUniformLocation(gl_objects[program], read_cstring(name));
            let id = -1;
            if (location !== null) {
                gl_uniform_locations.push(location);
                id = gl_uniform_locations.length - 1;
            }
            return id;
        },
        glLinkProgram: program => gl.linkProgram(gl_objects[program]),
        glPixelStorei: (name, value) => gl.pixelStorei(name, value),
        glReadPixels: (x, y, width, height, format, type, pointer) => gl.readPixels(x, y, width, height, format, type, gl_pixel_view(type), gl_pixel_offset(type, pointer)),
        glRenderbufferStorage: (target, format, width, height) => gl.renderbufferStorage(target, format, width, height),
        glScissor: (x, y, width, height) => gl.scissor(x, y, width, height),
        glShaderSource: (shader, count, strings_pointer, lengths_pointer) => {
            const pointers = memory_u32();
            const lengths = memory_i32();
            let source = "";
            for (let i = 0; i < count; i += 1) {
                const pointer = pointers[(strings_pointer >> 2) + i];
                const length = lengths_pointer == 0 ? -1 : lengths[(lengths_pointer >> 2) + i];
                source += length < 0 ? read_cstring(pointer) : read_string(pointer, length);
            }
            gl.shaderSource(gl_objects[shader], source);
        },
        glTexImage2D: (target, level, internal_format, width, height, border, format, type, pixels) => {
            if (pixels == 0) gl.texImage2D(target, level, internal_format, width, height, border, format, type, null);
            else gl.texImage2D(target, level, internal_format, width, height, border, format, type, gl_pixel_view(type), gl_pixel_offset(type, pixels));
        },
        glTexParameteri: (target, name, value) => gl.texParameteri(target, name, value),
        glTexSubImage2D: (target, level, x, y, width, height, format, type, pixels) => gl.texSubImage2D(target, level, x, y, width, height, format, type, gl_pixel_view(type), gl_pixel_offset(type, pixels)),
        glUniform1i: (location, value) => gl.uniform1i(gl_uniform_locations[location] ?? null, value),
        glUniform2f: (location, x, y) => gl.uniform2f(gl_uniform_locations[location] ?? null, x, y),
        glUniformBlockBinding: (program, index, binding) => gl.uniformBlockBinding(gl_objects[program], index, binding),
        glUseProgram: program => gl.useProgram(gl_objects[program]),
        glVertexAttribDivisor: (index, divisor) => gl.vertexAttribDivisor(index, divisor),
        glVertexAttribIPointer: (index, size, type, stride, offset) => gl.vertexAttribIPointer(index, size, type, stride, offset),
        glVertexAttribPointer: (index, size, type, normalised, stride, offset) => gl.vertexAttribPointer(index, size, type, normalised != 0, stride, offset),
        glViewport: (x, y, width, height) => gl.viewport(x, y, width, height),
    };

    const imports = { env: {
        ...gl_imports,
        js_file_write: (name_cstring, pointer, count) => {
            const bytes = memory_u8().slice(pointer, pointer + count);
            const name = read_cstring(name_cstring);

            console.assert(!name.includes("/") && !name.includes("\\"), "js_file_write: path separators forbidden in name", name);

            const blob = new Blob([bytes]);
            const a = document.createElement("a");
            a.href = URL.createObjectURL(blob);
            a.download = name;
            a.click();
            URL.revokeObjectURL(a.href);
        },
        js_performance_now: () => {
            return performance.now();
        },
        // NOTE(felix): Must match Cursor_Shape in base.h.
        js_set_cursor_shape: shape => {
            canvas.style.cursor = ["", "none", "col-resize", "row-resize", "nwse-resize", "nesw-resize", "text"][shape];
        },
        js_clipboard_text_set: (pointer, count) => {
            const text = new TextDecoder().decode(memory_u8().subarray(pointer, pointer + count));
            navigator.clipboard.writeText(text).catch(error => console.warn("clipboard write refused:", error));
        },
        // NOTE(felix): Must match App_Text_Input_Flag_* in base.h.
        js_text_input_set: (is_active, field_changed, left, top, right, bottom, flags) => {
            const is_multi_line = (flags & (1 << 0)) !== 0;
            const is_search = (flags & (1 << 1)) !== 0;
            const canvas_rectangle = canvas.getBoundingClientRect();
            const height = Math.max((bottom - top) / devicePixelRatio, 1);
            const style = text_input.style;
            style.left = `${canvas_rectangle.left + left / devicePixelRatio}px`;
            style.top = `${canvas_rectangle.top + top / devicePixelRatio}px`;
            style.height = `${height}px`;
            style.fontSize = `${height}px`;
            style.lineHeight = `${height}px`;
            text_input.enterKeyHint = is_multi_line ? "enter" : is_search ? "search" : "done";
            text_input.inputMode = is_search ? "search" : "text";
            const ends = text_input_is_active && (!is_active || field_changed);
            if (ends) {
                text_input_is_active = false;
                const had_focus = document.activeElement === text_input;
                text_input.blur();
                text_input.value = "";
                if (had_focus && !is_active) canvas.focus({ preventScroll: true });
            }
            if (is_active && !text_input_is_active) {
                text_input_is_active = true;
                text_input.value = "";
                text_input.focus({ preventScroll: true });
            }
        },
        js_window_title_set: (pointer, count) => {
            document.title = read_string(pointer, count);
        },
        js_window_dark_set: is_dark => {
            document.documentElement.style.colorScheme = is_dark ? "dark" : "light";
        },
        os_exit_js: code => {
            throw new Error(`os_exit(${code})`);
        },
        os_write_console_js: (pointer, count) => {
            console.log(read_string(pointer, count));
        },
    } };

    const module_url = new URL(import.meta.url);
    module_url.pathname = module_url.pathname.replace(/\.js$/, ".wasm");
    wasm = await WebAssembly.instantiateStreaming(fetch(module_url), imports);
    const exports = wasm.instance.exports;

    // NOTE(felix): Must match App_Preference_* in base.h.
    const preference_queries = [
        { query: matchMedia("(prefers-color-scheme: dark)"), flag: 1 << 0 },
        { query: matchMedia("(prefers-contrast: more)"), flag: 1 << 1 },
        { query: matchMedia("(forced-colors: active)"), flag: 1 << 1 },
        { query: matchMedia("(prefers-reduced-motion: reduce)"), flag: 1 << 2 },
        { query: matchMedia("(prefers-reduced-transparency: reduce)"), flag: 1 << 3 },
    ];
    const preferences_send = () => exports.platform__preferences_set(preference_queries.reduce((flags, entry) => entry.query.matches ? flags | entry.flag : flags, 0));
    for (const entry of preference_queries) entry.query.addEventListener("change", preferences_send);
    preferences_send();

    exports.platform__start();

    const window_focus_send = () => exports.platform__window_focus_set(document.hasFocus() && (document.activeElement === canvas || document.activeElement === text_input));
    for (const target of [window, canvas, text_input]) {
        target.addEventListener("focus", window_focus_send);
        target.addEventListener("blur", window_focus_send);
    }
    window_focus_send();
    window.addEventListener("blur", () => exports.platform__keys_release());

    let mouse_x = 0, mouse_y = 0;
    canvas.addEventListener("mousemove", e => {
        const rect = canvas.getBoundingClientRect();
        mouse_x = (e.clientX - rect.left) * devicePixelRatio;
        mouse_y = (e.clientY - rect.top) * devicePixelRatio;
    });

    function write_js_string(string) {
        const temp_js_string_capacity = 1 << 16;
        const bytes = new TextEncoder().encode(string).subarray(0, temp_js_string_capacity);
        const buffer = exports.platform__get_temp_js_string_buffer();
        memory_u8().set(bytes, buffer);
        return [buffer, bytes.length];
    }
    const text_input_composition_send = () => {
        const value = text_input.value;
        const caret = new TextEncoder().encode(value.slice(0, text_input.selectionEnd)).length;
        const [buffer, length] = write_js_string(value);
        exports.platform__on_composition(buffer, length, caret);
    };
    const text_input_commit = () => {
        const text = text_input.value;
        text_input.value = "";
        exports.platform__on_composition(0, 0, 0);
        if (text.length > 0) {
            const [buffer, length] = write_js_string(text);
            exports.platform__on_text(buffer, length);
        }
    };
    text_input.addEventListener("input", e => {
        if (text_input_is_active && e.isComposing) text_input_composition_send();
        if (text_input_is_active && !e.isComposing) text_input_commit();
    });
    text_input.addEventListener("compositionend", () => {
        if (text_input_is_active) text_input_commit();
    });

    const key_down = e => {
        const is_composing = e.isComposing || e.keyCode === 229;
        const is_command = e.metaKey || (e.ctrlKey && !e.altKey);
        const is_paste_key = is_command && e.code === "KeyV";
        const is_in_text_input = e.target === text_input;
        if (!is_composing && !is_paste_key) {
            const [buffer, length] = write_js_string(e.code);
            exports.platform__on_key_down(buffer, length);
        }
        const is_one_character = [...e.key].length === 1;
        if (!is_composing && !is_in_text_input && is_one_character && !is_command) {
            const [text_buffer, text_length] = write_js_string(e.key);
            exports.platform__on_text(text_buffer, text_length);
        }
        const default_edits_text_input = is_command || e.key === "Enter" || e.key === "Tab";
        if (is_in_text_input && !is_composing && !is_paste_key && default_edits_text_input) e.preventDefault();
    };
    const key_up = e => {
        const [buffer, length] = write_js_string(e.code);
        exports.platform__on_key_up(buffer, length);
    };
    canvas.addEventListener("keydown", key_down);
    text_input.addEventListener("keydown", key_down);
    canvas.addEventListener("keyup", key_up);
    text_input.addEventListener("keyup", key_up);
    document.addEventListener("paste", e => {
        if (document.activeElement === canvas || document.activeElement === text_input) {
            e.preventDefault();
            const text = e.clipboardData.getData("text/plain");
            const clipboard_capacity = 1 << 20;
            const clipboard_pointer = exports.platform__clipboard_buffer();
            const clipboard = memory_u8().subarray(clipboard_pointer, clipboard_pointer + clipboard_capacity);
            const { written } = new TextEncoder().encodeInto(text, clipboard);
            exports.platform__on_paste(written);
        }
    });

    canvas.addEventListener("mousedown", e => {
        const rect = canvas.getBoundingClientRect();
        mouse_x = (e.clientX - rect.left) * devicePixelRatio;
        mouse_y = (e.clientY - rect.top) * devicePixelRatio;
        exports.platform__on_mouse_down(e.button);
        update_and_render();
        if (text_input_is_active) {
            e.preventDefault();
            text_input.focus({ preventScroll: true });
        }
    });
    canvas.addEventListener("mouseup", e => exports.platform__on_mouse_up(e.button));
    for (const target of [canvas, text_input]) target.addEventListener("contextmenu", e => e.preventDefault());
    canvas.addEventListener("wheel", e => {
        const has_focus = document.activeElement === canvas || document.activeElement === text_input;
        if (has_focus) {
            e.preventDefault();
            exports.platform__on_scroll(e.deltaX, e.deltaY);
        }
    }, { passive: false });

    function update_and_render() {
        const real_width = Math.round(canvas.clientWidth * devicePixelRatio);
        const real_height = Math.round(canvas.clientHeight * devicePixelRatio);
        if (canvas.width != real_width || canvas.height != real_height) {
            canvas.width = real_width;
            canvas.height = real_height;
        }
        exports.platform__update_and_render(real_width, real_height, mouse_x, mouse_y, devicePixelRatio);
    }
    function frame() {
        update_and_render();
        requestAnimationFrame(frame);
    }
    requestAnimationFrame(frame);
}
