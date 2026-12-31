// https://github.com/felix-u 2026-12-28
// Public domain. NO WARRANTY - use at your own risk.

#if !defined(TIME_H)
#define TIME_H


#if defined(__wasm__) || defined(__wasm32__)
    #define TIME_OS_POSIX   0
    #define TIME_OS_WASM    1
    #define TIME_OS_WINDOWS 0
#elif defined(_WIN32)
    #define TIME_OS_POSIX   0
    #define TIME_OS_WASM    0
    #define TIME_OS_WINDOWS 1
#else
    // NOTE(felix): it may be good to distinguish between non-Windows OSes
    #define TIME_OS_POSIX   1
    #define TIME_OS_WASM    0
    #define TIME_OS_WINDOWS 0
#endif

#if !defined(TIME_NO_SYSTEM_INCLUDE)
    #if TIME_OS_WINDOWS
        #if defined(_MSC_VER)
            #pragma comment(lib, "Ntdll.lib")
        #endif
    #elif TIME_OS_POSIX
        #include <time.h>
    #endif
#endif

#if !defined(TIME_FUNCTION)
    #define TIME_FUNCTION
#endif

typedef struct {
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int second;
} Time_Calendar;

typedef struct {
    double *samples;
    unsigned count;
    unsigned index;
    double last_timestamp;
    _Bool filled_all_samples_at_least_once;
} Time_Averaged_Sampler;

TIME_FUNCTION double                time_relative_timestamp(void);
TIME_FUNCTION double                time_averaged_sample_elapsed_seconds(Time_Averaged_Sampler *sampler);
TIME_FUNCTION Time_Averaged_Sampler time_averaged_sampler(double *samples, unsigned sample_count);
TIME_FUNCTION Time_Calendar         time_calendar_local(void);
TIME_FUNCTION double                time_seconds_between_relative_timestamps(double former, double latter);


#endif // TIME_H


#if defined(TIME_IMPLEMENTATION)


#if TIME_OS_WASM && !defined(TIME_JS_PERFORMANCE_NOW)
    #error "define `double TIME_JS_PERFORMANCE_NOW(void)` (intended to be used with performance.now() from JS)"
#endif

#if TIME_OS_WASM && !defined(TIME_JS_DATE_NOW)
    #error "define `double TIME_JS_DATE_NOW(void)` (intended to be used with Date.now() from JS)"
#endif

#if TIME_OS_WASM && !defined(TIME_JS_DATE_GET_TIMEZONE_OFFSET)
    #error "define `double TIME_JS_DATE_GET_TIMEZONE_OFFSET(double date)` (intended to be used with new Date(date).getTimezoneOffset() from JS)"
#endif

#if TIME_OS_WINDOWS
    unsigned char RtlQueryPerformanceCounter(long long *PerformanceCounter);
    unsigned char RtlQueryPerformanceFrequency(long long *PerformanceFrequency);

    typedef struct {
        short Year;
        short Month;
        short Day;
        short Hour;
        short Minute;
        short Second;
        short Milliseconds;
        short Weekday;
    } TIME__TIME_FIELDS;
    long NtQuerySystemTime(long long *SystemTime);
    long RtlSystemTimeToLocalTime(long long *SystemTime, long long *LocalTime);
    void RtlTimeToTimeFields(long long *Time, TIME__TIME_FIELDS *TimeFields);
#elif TIME_OS_POSIX
    #if defined(CLOCK_MONOTONIC)
        #define TIME__CLOCK_MONOTONIC CLOCK_MONOTONIC
    #elif defined(__APPLE__)
        #define TIME__CLOCK_MONOTONIC 6
    #elif defined(__linux__)
        #define TIME__CLOCK_MONOTONIC 1
    #else
        #error "UNIMPLEMENTED: the value of CLOCK_MONOTONIC on this OS"
    #endif
#endif

TIME_FUNCTION double time_relative_timestamp(void) {
    double result = 0;

    #if TIME_OS_WINDOWS
    {
        static long long ticks_per_second = 0;
        if (ticks_per_second == 0) (void)RtlQueryPerformanceFrequency(&ticks_per_second);

        long long ticks = 0;
        (void)RtlQueryPerformanceCounter(&ticks);
        result = (double)ticks / (double)ticks_per_second;
    }
    #elif TIME_OS_POSIX
    {
        struct timespec spec = {0};
        (void)clock_gettime(TIME__CLOCK_MONOTONIC, &spec);
        double nanoseconds = (double)spec.tv_nsec;
        result = (double)spec.tv_sec + nanoseconds * 1e-9;
    }
    #elif TIME_OS_WASM
    {
        double milliseconds = TIME_JS_PERFORMANCE_NOW();
        result = milliseconds * 0.001;
    }
    #else
        #error "UNIMPLEMENTED"
    #endif

    return result;
}

TIME_FUNCTION double time_averaged_sample_elapsed_seconds(Time_Averaged_Sampler *sampler) {
    double average = 0;
    double now = time_relative_timestamp();

    if (sampler->last_timestamp != 0.0) {
        double elapsed = time_seconds_between_relative_timestamps(sampler->last_timestamp, now);

        sampler->samples[sampler->index] = elapsed;

        if (sampler->index + 1 == sampler->count) sampler->filled_all_samples_at_least_once = 1;

        unsigned sample_max = sampler->filled_all_samples_at_least_once ? sampler->count : sampler->index + 1;
        sampler->index += 1;
        sampler->index %= sampler->count;

        for (unsigned i = 0; i < sample_max; i += 1) average += sampler->samples[i];
        average /= (double)sample_max;
    }

    sampler->last_timestamp = now;
    return average;
}

TIME_FUNCTION Time_Averaged_Sampler time_averaged_sampler(double *samples, unsigned sample_count) {
    Time_Averaged_Sampler sampler = { .samples = samples, .count = sample_count };
    return sampler;
}

TIME_FUNCTION Time_Calendar time_calendar_local(void) {
    Time_Calendar calendar = {0};

    #if TIME_OS_WINDOWS
    {
        long long system_time = 0;
        (void)NtQuerySystemTime(&system_time);
        long long local_time = 0;
        (void)RtlSystemTimeToLocalTime(&system_time, &local_time);
        TIME__TIME_FIELDS fields = {0};
        RtlTimeToTimeFields(&local_time, &fields);
        calendar = (Time_Calendar){ .year = fields.Year, .month = fields.Month, .day = fields.Day, .hour = fields.Hour, .minute = fields.Minute, .second = fields.Second };
    }
    #elif TIME_OS_POSIX
    {
        time_t now = time(0);
        struct tm local = {0};
        (void)localtime_r(&now, &local);
        calendar = (Time_Calendar){ .year = local.tm_year + 1900, .month = local.tm_mon + 1, .day = local.tm_mday, .hour = local.tm_hour, .minute = local.tm_min, .second = local.tm_sec };
    }
    #elif TIME_OS_WASM
    {
        enum { SECONDS_PER_DAY = 86400, DAYS_PER_ERA = 146097, DAYS_FROM_YEAR_0_MARCH_TO_1970 = 719468 };
        double milliseconds_utc = TIME_JS_DATE_NOW();
        double minutes_behind_utc = TIME_JS_DATE_GET_TIMEZONE_OFFSET(milliseconds_utc);
        long long seconds = (long long)(milliseconds_utc / 1000 - minutes_behind_utc * 60);
        long long second_of_day = seconds % SECONDS_PER_DAY;
        long long days_from_march = seconds / SECONDS_PER_DAY + DAYS_FROM_YEAR_0_MARCH_TO_1970;
        long long day_of_era = days_from_march % DAYS_PER_ERA;
        long long year_of_era = (day_of_era - day_of_era / 1460 + day_of_era / 36524 - day_of_era / 146096) / 365;
        long long day_of_year = day_of_era - (365 * year_of_era + year_of_era / 4 - year_of_era / 100);
        long long month_from_march = (5 * day_of_year + 2) / 153;
        long long day = day_of_year - (153 * month_from_march + 2) / 5 + 1;
        long long month = month_from_march < 10 ? month_from_march + 3 : month_from_march - 9;
        long long era = days_from_march / DAYS_PER_ERA;
        long long year = year_of_era + era * 400 + (month <= 2 ? 1 : 0);
        calendar = (Time_Calendar){
            .year = (int)year,
            .month = (int)month,
            .day = (int)day,
            .hour = (int)(second_of_day / 3600),
            .minute = (int)(second_of_day / 60 % 60),
            .second = (int)(second_of_day % 60),
        };
    }
    #else
        #error "UNIMPLEMENTED"
    #endif

    return calendar;
}

TIME_FUNCTION double time_seconds_between_relative_timestamps(double former, double latter) {
    return latter - former;
}


#endif // TIME_IMPLEMENTATION
