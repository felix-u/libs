// https://github.com/felix-u 2026-12-28
// Public domain. NO WARRANTY - use at your own risk.

#if !defined(PNG_H)
#define PNG_H


#if !defined(PNG_FUNCTION)
    #define PNG_FUNCTION
#endif

typedef struct {
    unsigned char *bytes;
    unsigned count;
} png_File;

PNG_FUNCTION png_File png_encode(const unsigned *pixels, int width, int height, void *memory);
PNG_FUNCTION unsigned long long png_encode_memory_size(int width, int height);


#endif // PNG_H


#if defined(PNG_IMPLEMENTATION)


#if !defined(PNG_ASSERT)
    #include <assert.h>
    #define PNG_ASSERT assert
#endif

enum { PNG__FILTER_TYPE_SIZE = 1, PNG__BYTES_PER_PIXEL = 4 };

enum { PNG__HASH_BITS = 14, PNG__HASH_COUNT = 1 << PNG__HASH_BITS };

enum {
    PNG__SYMBOL_9_BIT_CODES_START = 144,
    PNG__SYMBOL_END_OF_BLOCK = 256,
    PNG__SYMBOL_7_BIT_CODES_START = PNG__SYMBOL_END_OF_BLOCK,
    PNG__SYMBOL_LENGTH_START = 257,
    PNG__SYMBOL_LENGTH_8_BIT_CODES_START = 280,
    PNG__SYMBOL_LENGTH_MAX = 285,
};

typedef struct {
    unsigned char *bytes;
    unsigned count;
    unsigned bits;
    int bit_count;
} png__Writer;

static int png__absolute(int x) {
    return x < 0 ? -x : x;
}

static void png__write_big_endian(png__Writer *writer, unsigned value) {
    for (int shift = 24; shift >= 0; shift -= 8) {
        writer->bytes[writer->count] = (unsigned char)(value >> shift);
        writer->count += 1;
    }
}

static void png__write_bits(png__Writer *writer, unsigned value, int bit_count) {
    writer->bits |= value << writer->bit_count;
    int bits_left_count = writer->bit_count + bit_count;
    for (; bits_left_count >= 8; bits_left_count -= 8) {
        writer->bytes[writer->count] = (unsigned char)writer->bits;
        writer->count += 1;
        writer->bits >>= 8;
    }
    writer->bit_count = bits_left_count;
}

static void png__write_bits_highest_first(png__Writer *writer, unsigned value, int bit_count) {
    unsigned reversed = 0;
    for (int i = 0; i < bit_count; i += 1) reversed |= (value >> i & 1) << (bit_count - 1 - i);
    png__write_bits(writer, reversed, bit_count);
}

static void png__write_chunk_end(png__Writer *writer, unsigned chunk_start) {
    enum { LENGTH_SIZE = 4, CHUNK_TYPE_SIZE = 4 };
    unsigned chunk_end = writer->count;
    unsigned crc = ~0u;
    for (unsigned i = chunk_start + LENGTH_SIZE; i < chunk_end; i += 1) {
        crc ^= writer->bytes[i];
        for (int bit = 0; bit < 8; bit += 1) {
            static const unsigned CRC_POLYNOMIAL_REVERSED = 0xedb88320;
            crc = crc >> 1 ^ (crc & 1 ? CRC_POLYNOMIAL_REVERSED : 0);
        }
    }
    writer->count = chunk_start;
    png__write_big_endian(writer, chunk_end - chunk_start - LENGTH_SIZE - CHUNK_TYPE_SIZE);
    writer->count = chunk_end;
    png__write_big_endian(writer, ~crc);
}

static unsigned png__write_chunk_start(png__Writer *writer, unsigned chunk_type) {
    unsigned chunk_start = writer->count;
    png__write_big_endian(writer, 0);
    png__write_big_endian(writer, chunk_type);
    return chunk_start;
}

static void png__write_symbol(png__Writer *writer, unsigned symbol) {
    enum {
        CODE_7_BIT_START = 0x00,
        CODE_8_BIT_START = 0x30,
        CODE_8_BIT_LENGTH_START = 0xc0,
        CODE_9_BIT_START = 0x190,
    };
    if (symbol < PNG__SYMBOL_9_BIT_CODES_START) png__write_bits_highest_first(writer, CODE_8_BIT_START + symbol, 8);
    else if (symbol < PNG__SYMBOL_7_BIT_CODES_START) png__write_bits_highest_first(writer, CODE_9_BIT_START + symbol - PNG__SYMBOL_9_BIT_CODES_START, 9);
    else if (symbol < PNG__SYMBOL_LENGTH_8_BIT_CODES_START) png__write_bits_highest_first(writer, CODE_7_BIT_START + symbol - PNG__SYMBOL_7_BIT_CODES_START, 7);
    else png__write_bits_highest_first(writer, CODE_8_BIT_LENGTH_START + symbol - PNG__SYMBOL_LENGTH_8_BIT_CODES_START, 8);
}

PNG_FUNCTION png_File png_encode(const unsigned *pixels, int width, int height, void *memory) {
    int row_size = PNG__FILTER_TYPE_SIZE + PNG__BYTES_PER_PIXEL * width;
    int filtered_count = row_size * height;
    int *newest_with_hash = memory;
    int *previous_with_same_hash = newest_with_hash + PNG__HASH_COUNT;
    unsigned char *filtered = (unsigned char *)(previous_with_same_hash + filtered_count);
    png__Writer writer = { .bytes = filtered + filtered_count };

    static const unsigned SIGNATURE[2] = { 0x89504e47, 0x0d0a1a0a };
    png__write_big_endian(&writer, SIGNATURE[0]);
    png__write_big_endian(&writer, SIGNATURE[1]);

    enum { IHDR = 0x49484452, IDAT = 0x49444154, IEND = 0x49454e44 };

    unsigned header_chunk = png__write_chunk_start(&writer, IHDR);
    png__write_big_endian(&writer, (unsigned)width);
    png__write_big_endian(&writer, (unsigned)height);
    enum { BIT_DEPTH = 8 };
    enum { COLOR_TYPE_TRUECOLOR_WITH_ALPHA = 6 };
    enum { COMPRESSION_METHOD_DEFLATE = 0 };
    enum { FILTER_METHOD_ADAPTIVE = 0 };
    enum { INTERLACE_METHOD_NONE = 0 };
    png__write_bits(&writer, BIT_DEPTH, 8);
    png__write_bits(&writer, COLOR_TYPE_TRUECOLOR_WITH_ALPHA, 8);
    png__write_bits(&writer, COMPRESSION_METHOD_DEFLATE, 8);
    png__write_bits(&writer, FILTER_METHOD_ADAPTIVE, 8);
    png__write_bits(&writer, INTERLACE_METHOD_NONE, 8);
    png__write_chunk_end(&writer, header_chunk);

    for (int y = 0; y < height; y += 1) {
        enum {
            FILTER_TYPE_NONE = 0,
            FILTER_TYPE_SUB,
            FILTER_TYPE_UP,
            FILTER_TYPE_AVERAGE,
            FILTER_TYPE_PAETH,
            FILTER_TYPE_COUNT,
        };
        const unsigned *row = &pixels[y * width];
        unsigned char *filtered_row = &filtered[y * row_size];
        int best_filter = FILTER_TYPE_NONE;
        int best_sum = 0;
        for (int try_index = 0; try_index <= FILTER_TYPE_COUNT; try_index += 1) {
            _Bool is_final = try_index == FILTER_TYPE_COUNT;
            int filter = is_final ? best_filter : try_index;
            filtered_row[0] = (unsigned char)filter;
            int sum = 0;
            for (int x = 0; x < width; x += 1) {
                unsigned left_pixel = x > 0 ? row[x - 1] : 0;
                unsigned up_pixel = y > 0 ? row[x - width] : 0;
                unsigned up_left_pixel = x > 0 && y > 0 ? row[x - width - 1] : 0;
                for (int channel = 0; channel < PNG__BYTES_PER_PIXEL; channel += 1) {
                    int shift = 24 - 8 * channel;
                    int left = (int)(left_pixel >> shift & 0xff);
                    int up = (int)(up_pixel >> shift & 0xff);

                    int guess = 0;
                    switch (filter) {
                        case FILTER_TYPE_NONE: guess = 0; break;
                        case FILTER_TYPE_SUB: guess = left; break;
                        case FILTER_TYPE_UP: guess = up; break;
                        case FILTER_TYPE_AVERAGE: guess = (left + up) / 2; break;
                        case FILTER_TYPE_PAETH:
                        default: {
                            int up_left = (int)(up_left_pixel >> shift & 0xff);
                            guess = up_left;
                            int distance_to_up = png__absolute(left - up_left);
                            int distance_to_up_left = png__absolute(left + up - 2 * up_left);
                            if (distance_to_up <= distance_to_up_left) guess = up;
                            int distance_to_left = png__absolute(up - up_left);
                            if (distance_to_left <= distance_to_up && distance_to_left <= distance_to_up_left) guess = left;
                        } break;
                    }

                    unsigned char difference = (unsigned char)((int)(row[x] >> shift & 0xff) - guess);
                    filtered_row[PNG__FILTER_TYPE_SIZE + PNG__BYTES_PER_PIXEL * x + channel] = difference;
                    sum += difference < 128 ? difference : 256 - difference;
                }
            }
            if (try_index == 0 || sum < best_sum) {
                best_sum = sum;
                best_filter = filter;
            }
        }
    }

    unsigned data_chunk = png__write_chunk_start(&writer, IDAT);
    enum { CM_DEFLATE = 8 };
    enum { CINFO_WINDOW_SIZE_32K = 7 };
    enum { FCHECK = 1 };
    enum { FDICT_NONE = 0 };
    enum { FLEVEL_FASTEST = 0 };
    png__write_bits(&writer, CM_DEFLATE, 4);
    png__write_bits(&writer, CINFO_WINDOW_SIZE_32K, 4);
    png__write_bits(&writer, FCHECK, 5);
    png__write_bits(&writer, FDICT_NONE, 1);
    png__write_bits(&writer, FLEVEL_FASTEST, 2);

    enum { BFINAL = 1 };
    enum { BTYPE_FIXED_HUFFMAN = 1 };
    png__write_bits(&writer, BFINAL, 1);
    png__write_bits(&writer, BTYPE_FIXED_HUFFMAN, 2);

    for (int i = 0; i < PNG__HASH_COUNT; i += 1) newest_with_hash[i] = -1;
    int bytes_left_in_match = 0;
    for (int i = 0; i < filtered_count; i += 1) {
        enum { MATCH_MIN = 3, MATCH_MAX = 258, DISTANCE_MAX = 32768, TRY_COUNT = 32 };
        _Bool starts_here = bytes_left_in_match == 0;
        int match_length = 0;
        int match_distance = 0;

        if (i + MATCH_MIN <= filtered_count) {
            unsigned next_bytes = (unsigned)filtered[i] | (unsigned)filtered[i + 1] << 8 | (unsigned)filtered[i + 2] << 16;
            static const unsigned HASH_MULTIPLIER = 2654435761;
            unsigned hash = next_bytes * HASH_MULTIPLIER >> (32 - PNG__HASH_BITS);
            int candidate = newest_with_hash[hash];
            for (int try_index = 0; starts_here && try_index < TRY_COUNT && candidate >= 0 && i - candidate <= DISTANCE_MAX; try_index += 1) {
                int length = 0;
                while (length < MATCH_MAX && i + length < filtered_count && filtered[candidate + length] == filtered[i + length]) length += 1;
                if (length > match_length) {
                    match_length = length;
                    match_distance = i - candidate;
                }
                candidate = previous_with_same_hash[candidate];
            }
            previous_with_same_hash[i] = newest_with_hash[hash];
            newest_with_hash[hash] = i;
        }

        if (starts_here && match_length < MATCH_MIN) png__write_symbol(&writer, filtered[i]);
        if (starts_here && match_length >= MATCH_MIN) {
            enum { LENGTH_SYMBOLS_PER_EXTRA_BIT = 4, LENGTH_EXTRA_BITS_MAX = 5 };
            unsigned length = (unsigned)(match_length - MATCH_MIN);
            int length_extra_bits = 0;
            while (length_extra_bits < LENGTH_EXTRA_BITS_MAX && length >> length_extra_bits >= 2 * LENGTH_SYMBOLS_PER_EXTRA_BIT) length_extra_bits += 1;
            if (match_length == MATCH_MAX) png__write_symbol(&writer, PNG__SYMBOL_LENGTH_MAX);
            else {
                png__write_symbol(&writer, PNG__SYMBOL_LENGTH_START + LENGTH_SYMBOLS_PER_EXTRA_BIT * (unsigned)length_extra_bits + (length >> length_extra_bits));
                png__write_bits(&writer, length & ((1u << length_extra_bits) - 1), length_extra_bits);
            }

            enum { DISTANCE_CODE_BITS = 5, DISTANCE_CODES_PER_EXTRA_BIT = 2, DISTANCE_EXTRA_BITS_MAX = 13 };
            unsigned distance = (unsigned)(match_distance - 1);
            int distance_extra_bits = 0;
            while (distance_extra_bits < DISTANCE_EXTRA_BITS_MAX && distance >> distance_extra_bits >= 2 * DISTANCE_CODES_PER_EXTRA_BIT) distance_extra_bits += 1;
            png__write_bits_highest_first(&writer, DISTANCE_CODES_PER_EXTRA_BIT * (unsigned)distance_extra_bits + (distance >> distance_extra_bits), DISTANCE_CODE_BITS);
            png__write_bits(&writer, distance & ((1u << distance_extra_bits) - 1), distance_extra_bits);
            bytes_left_in_match = match_length;
        }
        if (bytes_left_in_match > 0) bytes_left_in_match -= 1;
    }
    png__write_symbol(&writer, PNG__SYMBOL_END_OF_BLOCK);
    png__write_bits(&writer, 0, (8 - writer.bit_count) % 8);

    enum { ADLER_BASE = 65521 };
    unsigned adler_s1 = 1;
    unsigned adler_s2 = 0;
    for (int i = 0; i < filtered_count; i += 1) {
        adler_s1 = (adler_s1 + filtered[i]) % ADLER_BASE;
        adler_s2 = (adler_s2 + adler_s1) % ADLER_BASE;
    }
    png__write_big_endian(&writer, adler_s2 << 16 | adler_s1);
    png__write_chunk_end(&writer, data_chunk);

    unsigned end_chunk = png__write_chunk_start(&writer, IEND);
    png__write_chunk_end(&writer, end_chunk);
    return (png_File){ .bytes = writer.bytes, .count = writer.count };
}

PNG_FUNCTION unsigned long long png_encode_memory_size(int width, int height) {
    enum { PIXEL_COUNT_MAX = 1 << 28, CODE_BITS_MAX = 9, BYTES_OUTSIDE_PIXEL_DATA = 128 };
    PNG_ASSERT(width > 0 && height > 0 && width <= PIXEL_COUNT_MAX / height);

    unsigned long long filtered_count = (PNG__FILTER_TYPE_SIZE + PNG__BYTES_PER_PIXEL * (unsigned long long)width) * (unsigned long long)height;
    unsigned long long hash_size = (PNG__HASH_COUNT + filtered_count) * sizeof(int);
    unsigned long long file_size_max = filtered_count * CODE_BITS_MAX / 8 + BYTES_OUTSIDE_PIXEL_DATA;
    return hash_size + filtered_count + file_size_max;
}


#endif // PNG_IMPLEMENTATION
