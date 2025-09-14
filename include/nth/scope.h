/*
 *   Copyright (C) 2025 Ilya Makarov <ilya.makarov.592@gmail.com> (@nth-eye).
 *   All rights reserved.
 */

#ifndef NTH_SCOPE_H
#define NTH_SCOPE_H

#include <utility>

namespace nth {

/**
 * @brief Utility for executing callables upon scope exit. 
 * 
 * It cannot be dismissed or invoked prematurely, but doesn't 
 * have overhead of boolean flag, unlike `scope_fuse_t`.
 *
 * @tparam Fn Type of the callable to be executed.
 */
template<class Fn>
struct scope_exit_t {
    constexpr scope_exit_t(Fn&& fn) : fn(std::forward<Fn>(fn)) {}
    scope_exit_t(const scope_exit_t&) = delete;
    scope_exit_t& operator=(const scope_exit_t&) = delete;
    scope_exit_t(scope_exit_t&&) = delete;
    scope_exit_t& operator=(scope_exit_t&&) = delete;
    ~scope_exit_t() noexcept { fn(); }
private:
    Fn fn;
};

/**
 * @brief Utility for executing callables upon scope exit. 
 * 
 * Optionally invokes a callable when it goes out of scope. The invocation 
 * can be prevented by calling `defuse()`, or can be triggered prematurely 
 * using `invoke()`, after which it won't be called again upon destruction. 
 * 
 * @note There's a slight overhead compared to `scope_exit_t` due to the 
 * inclusion of a boolean flag to track the state.
 * 
 * @tparam Fn Type of the callable to be executed.
 */
template<class Fn>
struct scope_fuse_t {
    constexpr scope_fuse_t(Fn&& fn) : fn(std::forward<Fn>(fn)) {}
    scope_fuse_t(const scope_fuse_t&) = delete;
    scope_fuse_t& operator=(const scope_fuse_t&) = delete;
    scope_fuse_t(scope_fuse_t&&) = delete;
    scope_fuse_t& operator=(scope_fuse_t&&) = delete;
    ~scope_fuse_t() noexcept { invoke(); }
    constexpr operator bool() const noexcept { return !done; }
    constexpr void defuse() noexcept { done = true; }
    constexpr void invoke() noexcept
    {
        if (done == false) {
            done = true;
            fn();
        }
    }
private:
    Fn fn;
    bool done = false;
};

}

#endif
