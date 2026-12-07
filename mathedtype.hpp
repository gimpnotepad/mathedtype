/*
    SPDX-License-Identifier: MIT OR BSL-1.0
    Copyright (c) 2026 Gimpnotepad

    This header-only library is dual-licensed under the MIT license,
    or the Boost Software License 1.0.
    
    You can find licenses in the end of this header-only library.
*/

#ifndef MATHEDTYPE_HPP
#define MATHEDTYPE_HPP

#if defined(_MSVC_LANG)
#   if _MSVC_LANG < 202002L
#       error "Sorry, but this library requires C++20+."
#   endif
#else 
#   if !defined(__cplusplus) || (__cplusplus < 202002L)
#       error "Sorry, but this library requires C++20+."
#   endif
#endif

#include <cstddef>
#include <concepts>
#include <variant>
#include <string_view>
#include <utility>
#include <limits>

// namespace mathedtype
namespace mathedtype {
    inline constexpr std::string_view version = "0.2b";
    template<typename Number>
    concept IsANumber = std::totally_ordered<Number> && requires(Number a, Number b, Number& c){
        {a + b} -> std::convertible_to<Number>;
        {a - b} -> std::convertible_to<Number>;
        {a * b} -> std::convertible_to<Number>;
        {a / b} -> std::convertible_to<Number>;
        {a % b} -> std::convertible_to<Number>;
        {a += b} -> std::same_as<Number&>;
        {a -= b} -> std::same_as<Number&>;
        { Number{c} };
        {a ^ b} -> std::convertible_to<Number>;
        {a & b} -> std::convertible_to<Number>;
        {a | b} -> std::convertible_to<Number>;
    };
    template<typename Number>
    concept IsAFNumber = std::totally_ordered<Number> && requires(Number a, Number b, Number& c){
        {a + b} -> std::convertible_to<Number>;
        {a - b} -> std::convertible_to<Number>;
        {a * b} -> std::convertible_to<Number>;
        {a / b} -> std::convertible_to<Number>;
        {a += b} -> std::same_as<Number&>;
        {a -= b} -> std::same_as<Number&>;
        { Number{c} };
    };

    namespace detail {
        struct err_t {
            struct tag_detail {
                explicit tag_detail() = default;
            };
            constexpr explicit err_t(tag_detail) noexcept {}
        };
    }

    inline constexpr detail::err_t MT_Error{detail::err_t::tag_detail{}};

    template<mathedtype::IsANumber num>
    using NumOrErr = std::variant<num, mathedtype::detail::err_t>;
    template<typename any>
    using AnyOrErr = std::variant<any, mathedtype::detail::err_t>;

    template<typename T>
    [[nodiscard]] constexpr bool operator==(const AnyOrErr<T> a, const detail::err_t ) noexcept{
        return std::holds_alternative<detail::err_t>(a);
    }
    template<typename T>
    [[nodiscard]] constexpr bool operator!=(const AnyOrErr<T> a, const detail::err_t ) noexcept{
        return !(std::holds_alternative<detail::err_t>(a));
    }

    template<typename T>
    [[nodiscard]] constexpr bool is_err(const AnyOrErr<T>& res) noexcept {
        return res == MT_Error;
    } // redefined

    template<typename T>
    [[nodiscard]] constexpr T& get_val(AnyOrErr<T>& res) {
        return std::get<T>(res);
    }
    template<typename T>
    [[nodiscard]] constexpr const T& get_val(const AnyOrErr<T>& res) {
        return std::get<T>(res);
    }
    template<typename T>
    [[nodiscard]] constexpr T&& get_val(AnyOrErr<T>&& res) {
        return std::get<T>(std::move(res));
    }

    namespace math {
        template<mathedtype::IsANumber B>
        [[nodiscard]] constexpr NumOrErr<B> umodulo(const B& a, const B& b){
            if (b == B{0}) return MT_Error;
            B c = a % b;
            if constexpr (!std::unsigned_integral<B>)
                if(c < B{0})
                    c += (b < B{0}) ? -b : b;
            return c;
        }

        template<mathedtype::IsANumber B>
        [[nodiscard]] constexpr AnyOrErr<std::size_t> popcnt(B a) {
            if constexpr (!std::unsigned_integral<B>) {
                if (a<B{0}) return MT_Error;
            }
            std::size_t c = 0;
            while(a != B{0}){
               a &= (a - B{1});
               ++c;
            }
            return c;
        }

        template<mathedtype::IsAFNumber B>
        [[nodiscard]] constexpr AnyOrErr<B> safe_div(const B& a, const B& b){
            if constexpr (std::integral<B> || (B{1} / B{2} == 0)) {
                if (b == B{0}) return MT_Error;
                if constexpr (std::signed_integral<B>) {
                    if (a == std::numeric_limits<B>::lowest() && b == B{-1}) return MT_Error; // -2147483648 / -1 = #UB, Because in int, 2147483648 is too much.
                }
            }
            return a / b; // but you can get inf! :) it's feature
        }

        template<mathedtype::IsANumber T>
        [[nodiscard]] constexpr NumOrErr<T> factorial(T a){
            if (a < T{0}) return mathedtype::MT_Error;
            T res{1};
            for (T i{2}; i <= a; ++i){
                res*=i;
            }
            return res;
        }
    }
}
// end namespace mathedtype

#endif

/*
    MIT:
    Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files 
    (the "Software"), to deal in the Software without restriction, including without limitation the rights to use, copy, modify, merge, 
    publish, distribute, sublicense, and/or sell copies of the Software, and to permit persons to whom the Software is furnished to do so, 
    subject to the following conditions:

    The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.

    THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES
    OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE 
    LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR 
    IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

    BSL-1.0:
    Permission is hereby granted, free of charge, to any person or organization obtaining a copy of the software and accompanying documentation 
    covered by this license (the "Software") to use, reproduce, display, distribute, execute, and transmit the Software, and to prepare derivative 
    works of the Software, and to permit third-parties to whom the Software is furnished to do so, all subject to the following:

    The copyright notices in the Software and this entire statement, including the above license grant, this restriction and the following disclaimer, 
    must be included in all copies of the Software, in whole or in part, and all derivative works of the Software, unless such copies or derivative 
    works are solely in the form of machine-executable object code generated by a source language processor.

    THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, 
    FITNESS FOR A PARTICULAR PURPOSE, TITLE AND NON-INFRINGEMENT. IN NO EVENT SHALL THE COPYRIGHT HOLDERS OR ANYONE DISTRIBUTING THE SOFTWARE BE LIABLE 
    FOR ANY DAMAGES OR OTHER LIABILITY, WHETHER IN CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR 
    OTHER DEALINGS IN THE SOFTWARE.
*/