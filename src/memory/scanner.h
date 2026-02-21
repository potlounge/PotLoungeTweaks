#pragma once

#include <libhat/scanner.hpp>
#include <libhat/signature.hpp>

#include "result.h"
#include "signature.h"

namespace potlounge::scanner {
    namespace detail {
        template <is_signature sig_t>
        void scan() {
            constexpr auto pattern = hat::compile_signature<sig_t::pattern>();
            const auto result = hat::find_pattern(pattern, ".text");

            if (result.has_result()) {
                signature_result<sig_t>::value = result.get();
            }
        }

        template <is_signature... sig_t>
        void scan_all_runtime() {
            (scan<sig_t>(), ...);
        }

        template <typename signatures_t, std::size_t... Is>
        void scan_all_impl(std::index_sequence<Is...>) {
            scan_all_runtime<std::tuple_element_t<Is, signatures_t>...>();
        }
    }

    inline void scan_all() {
        constexpr std::size_t size = std::tuple_size_v<signature_list>;
        detail::scan_all_impl<signature_list>(
            std::make_index_sequence<size>{}
        );
    }
}