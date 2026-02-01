/*
 * Copyright (C) 2023 UA Project. All rights reserved.
 *
 * High resolution time interface using UAVCAN system clock
 * This provides a unified time interface with microsecond precision
 * based on UAVCAN's self-correcting clock system.
 */

#pragma once

#include <uavcan_stm32/uavcan_stm32.hpp> 

// High resolution absolute time type (microseconds since system start)
typedef std::uint64_t hrt_abstime;

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Get current absolute time in microseconds 
 * @details Uses UAVCAN's self-correcting UTC clock for high precision timing.
 *          This time source is automatically synchronized and corrected through
 *          the UAVCAN network time synchronization protocol.
 * @return Current time in microseconds since system start
 */
static inline hrt_abstime hrt_absolute_time(void)
{
    return uavcan_stm32::SystemClock::instance().getMonotonic().toUSec();
}

/**
 * @brief Get monotonic time in microseconds
 * @details Uses UAVCAN's monotonic clock which is guaranteed to never go backwards.
 *          This is suitable for measuring time intervals and timeouts.
 * @return Monotonic time in microseconds since system start
 */
static inline hrt_abstime hrt_monotonic_time(void)
{
    return uavcan_stm32::SystemClock::instance().getMonotonic().toUSec();
}


/**
 * @brief Convert absolute time to seconds
 * @param abstime Absolute time in microseconds
 * @return Time in seconds (floating point)
 */
static inline std::uint64_t hrt_absolute_time_to_s(hrt_abstime abstime)
{
    return static_cast<std::uint64_t>(abstime) / 1000000ULL;
}

/**
 * @brief Convert absolute time to milliseconds
 * @param abstime Absolute time in microseconds
 * @return Time in milliseconds
 */
static inline std::uint64_t hrt_absolute_time_to_ms(hrt_abstime abstime)
{
    return abstime / 1000ULL;
}

/**
 * @brief Get elapsed time since a reference time us
 * @param reference_time Reference time point
 * @return Elapsed time in microseconds
 */
static inline hrt_abstime hrt_elapsed_time(hrt_abstime reference_time)
{
    return hrt_monotonic_time() - reference_time;
}

/**
 * @brief Check if a timeout has elapsed
 * @param start_time Start time reference
 * @param timeout_us Timeout duration in microseconds
 * @return true if timeout has elapsed
 */
static inline bool hrt_timeout_elapsed(hrt_abstime start_time, hrt_abstime timeout_us)
{
    return hrt_elapsed_time(start_time) >= timeout_us;
}

#ifdef __cplusplus
}

namespace time_literals
{

// User-defined integer literals for different time units.
// The base unit is hrt_abstime in microseconds

constexpr hrt_abstime operator "" _s(unsigned long long seconds)
{
    return hrt_abstime(seconds * 1000000ULL);
}

constexpr hrt_abstime operator "" _ms(unsigned long long milliseconds)
{
    return hrt_abstime(milliseconds * 1000ULL);
}

constexpr hrt_abstime operator "" _us(unsigned long long microseconds)
{
    return hrt_abstime(microseconds);
}

} /* namespace time_literals */

// Time conversion utilities
namespace time_utils
{

/**
 * @brief Convert seconds to microseconds
 */
constexpr hrt_abstime seconds_to_us(double seconds)
{
    return static_cast<hrt_abstime>(seconds * 1000000.0);
}

/**
 * @brief Convert milliseconds to microseconds  
 */
constexpr hrt_abstime milliseconds_to_us(std::uint32_t milliseconds)
{
    return static_cast<hrt_abstime>(milliseconds) * 1000ULL;
}

/**
 * @brief Convert microseconds to seconds
 */
constexpr double us_to_seconds(hrt_abstime microseconds)
{
    return static_cast<double>(microseconds) / 1000000.0;
}

/**
 * @brief Convert microseconds to milliseconds
 */
constexpr std::uint64_t us_to_milliseconds(hrt_abstime microseconds)
{
    return microseconds / 1000ULL;
}

} /* namespace time_utils */

// High-level timing utilities
class Timer
{
private:
    hrt_abstime start_time_;
    hrt_abstime timeout_us_;
    bool use_monotonic_;

public:
    /**
     * @brief Constructor
     * @param timeout_us Timeout duration in microseconds
     * @param use_monotonic Use monotonic time instead of absolute time
     */
    explicit Timer(hrt_abstime timeout_us, bool use_monotonic = true) 
        : timeout_us_(timeout_us), use_monotonic_(use_monotonic)
    {
        reset();
    }

    /**
     * @brief Reset the timer
     */
    void reset()
    {
        start_time_ = use_monotonic_ ? hrt_monotonic_time() : hrt_absolute_time();
    }

    /**
     * @brief Check if timer has expired
     */
    bool expired() const
    {
        hrt_abstime current_time = use_monotonic_ ? hrt_monotonic_time() : hrt_absolute_time();
        return (current_time - start_time_) >= timeout_us_;
    }

    /**
     * @brief Get remaining time
     */
    hrt_abstime remaining() const
    {
        hrt_abstime current_time = use_monotonic_ ? hrt_monotonic_time() : hrt_absolute_time();
        hrt_abstime elapsed = current_time - start_time_;
        return (elapsed < timeout_us_) ? (timeout_us_ - elapsed) : 0;
    }

    /**
     * @brief Get elapsed time
     */
    hrt_abstime elapsed() const
    {
        hrt_abstime current_time = use_monotonic_ ? hrt_monotonic_time() : hrt_absolute_time();
        return current_time - start_time_;
    }
};

// Rate limiter utility
class RateLimiter
{
private:
    hrt_abstime last_time_;
    hrt_abstime interval_us_;

public:
    /**
     * @brief Constructor
     * @param rate_hz Desired rate in Hz
     */
    explicit RateLimiter(double rate_hz) 
        : last_time_(0), interval_us_(static_cast<hrt_abstime>(1000000.0 / rate_hz))
    {
    }

    /**
     * @brief Check if action should be performed
     * @return true if enough time has passed since last action
     */
    bool should_run()
    {
        hrt_abstime current_time = hrt_monotonic_time();
        if ((current_time - last_time_) >= interval_us_)
        {
            last_time_ = current_time;
            return true;
        }
        return false;
    }

    /**
     * @brief Force next run
     */
    void force_run()
    {
        last_time_ = 0;
    }
};

#endif /* __cplusplus */
