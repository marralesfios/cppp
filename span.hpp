#pragma once
#include<type_traits>
#include<utility>
#include<cstdint>
#include<cmath>
#include<ranges>
#include"type-traits.hpp"
#include"binary.hpp"
namespace cppp{
    template<typename T>
    class span{
        T* m;
        T* e;
        public:
            span(T* m,T* e) : m(m), e(e){}
            span(T* m,std::size_t s) : m(m), e(m+s){}
// this may dangle, but is OK when used responsibly
// libstdc++ std::span also suppresses this warning for its initializer_list constructor
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winit-list-lifetime"
            span(std::initializer_list<T> il) : m(il.begin()), e(il.end()){}
#pragma GCC diagnostic pop
            template<typename R> requires(std::ranges::contiguous_range<R>&&std::ranges::sized_range<R>)
            constexpr span(R&& r) noexcept : m(std::ranges::data(r)), e(m+std::ranges::size(r)){}
            constexpr span<copy_const_t<T,std::byte>> to_bytes() const noexcept{
                using M = copy_const_t<T,std::byte>*;
                return {reinterpret_cast<M>(m),reinterpret_cast<M>(e)};
            }
            constexpr T& operator[](std::size_t i) const noexcept{
                return m[i];
            }
            constexpr T& front() const noexcept{
                return *m;
            }
            constexpr T& back() const noexcept{
                return *(e-1);
            }
            constexpr span<T> partition(std::size_t n) noexcept{
                span<T> cutout{m,m+n};
                m += n;
                return cutout;
            }
            constexpr T& pop_front() noexcept{
                return *m++;
            }
            constexpr T& pop_back() noexcept{
                return *--e;
            }
            constexpr T* read(std::size_t n=1uz) noexcept{
                return std::exchange(m,m+n);
            }
            constexpr span<T> subspan(std::size_t start,std::size_t len=-1uz) const noexcept{
                return span<T>(m+start,std::min(len,size()));
            }
            constexpr span<T> slice(std::size_t start,std::size_t stop=-1uz) const noexcept{
                return span<T>(m+start,m+std::min(stop,size()));
            }
            constexpr T* begin() const noexcept{
                return m;
            }
            constexpr T* data() const noexcept{
                return m;
            }
            constexpr T* end() const noexcept{
                return e;
            }
            constexpr std::size_t size() const noexcept{
                return static_cast<std::size_t>(e-m);
            }
            constexpr bool empty() const noexcept{
                return m == e;
            }
    };
    template<typename R> requires(std::ranges::contiguous_range<R>&&std::ranges::sized_range<R>)
    span(const R& r) -> span<std::ranges::range_value_t<R>>;
    using byte_span = span<std::byte>;
    using frozen_byte_span = span<const std::byte>;
    template<typename I>
    constexpr I read(frozen_byte_span& v) noexcept{
        return read<I>(v.read(sizeof(I)));
    }
}
