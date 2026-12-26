#pragma once
#include "grid.h"
#include <type_traits>
#include <cstdio>
#include <cstdlib>

// The Blood embedding runtime returns a zero value on a refused call.
// Do not silently interpret such a zero as ammo, damage or simulation time.
template <auto function, class... Args>
static inline auto bloodCall(Args... args) {
    auto verify = [] {
        if (blood_last_trap_code() != 0) {
            fprintf(stderr, "GRIDLOCK Blood: %s\n", blood_last_trap_msg());
            abort();
        }
    };
    if constexpr (std::is_void_v<decltype(function(args...))>) {
        function(args...);
        verify();
    } else {
        auto result = function(args...);
        verify();
        return result;
    }
}
