#pragma once
#include<initializer_list>
#include<algorithm>
#include<cstdint>
#include<memory>
#include<cmath>
#include<span>
#include"binary.hpp"
namespace cppp{
    class bytes{
        std::byte* m;
        std::size_t l;
        std::size_t c;
        constexpr void _deallocate() noexcept{
            if(m) std::allocator<std::byte>().deallocate(m,c);
        }
        constexpr void _reallocate(std::size_t to){
            if(to){
                std::byte* nbuf = std::allocator<std::byte>().allocate(to);
                std::uninitialized_default_construct_n(nbuf,to);
                std::copy_n(m,l,nbuf);
                _deallocate();
                m = nbuf;
            }else{
                _deallocate();
                m = nullptr;
            }
            c = to;
        }
        public:
            constexpr bytes() noexcept : m(nullptr), l(0uz), c(0uz){}
            constexpr bytes(const bytes&) = delete;
            constexpr bytes(bytes&& other) noexcept : m(std::exchange(other.m,nullptr)), l(std::exchange(other.l,0uz)), c(std::exchange(other.c,0uz)){}
            constexpr bytes& operator=(const bytes&) = delete;
            constexpr bytes& operator=(bytes&& other) noexcept{
                std::byte* tmp = std::exchange(other.m,nullptr);
                _deallocate();
                l = std::exchange(other.l,0uz);
                c = std::exchange(other.c,0uz);
                m = tmp;
                return *this;
            }
            constexpr bytes(std::initializer_list<std::byte> b) : m(nullptr), l(0uz), c(0uz){
                std::ranges::copy(b,resb(b.size()));
            }
            constexpr bytes(frozenbuffer b) : m(nullptr), l(0uz), c(0uz){
                append(b);
            }
            constexpr bool empty() const noexcept{
                return !l;
            }
            constexpr void append(frozenbuffer b){
                std::ranges::copy(b,resb(b.size()));
            }
            constexpr std::byte* resb(std::size_t n){
                std::size_t old_size = l;
                resize(l+n);
                return m+old_size;
            }
            constexpr void append(std::byte v){
                *resb(1uz) = v;
            }
            constexpr void append(std::uint8_t v){
                append(std::byte{v});
            }
            template<typename I>
            constexpr void appendl(I v){
                write<I>(resb(sizeof(I)),v);
            }
            constexpr void reserve(std::size_t ns){
                ns = std::bit_ceil(ns);
                if(ns > c){
                    _reallocate(ns);
                }
            }
            constexpr void resize(std::size_t ns){
                reserve(ns);
                l = ns;
            }
            constexpr void resize(std::size_t ns,std::byte b){
                reserve(ns);
                if(ns>l){
                    std::fill(m+l,m+ns,b);
                }
                l = ns;
            }
            constexpr void clear(){
                _reallocate(0uz);
                l = 0;
            }
            constexpr std::byte& operator[](std::size_t ind) noexcept{
                return m[ind];
            }
            constexpr const std::byte& operator[](std::size_t ind) const noexcept{
                return m[ind];
            }
            constexpr std::byte* data() noexcept{
                return m;
            }
            constexpr const std::byte* data() const noexcept{
                return m;
            }
            using iterator = std::byte*;
            using const_iterator = const std::byte*;
            constexpr iterator begin() noexcept{
                return m;
            }
            constexpr const_iterator cbegin() const noexcept{
                return m;
            }
            constexpr const_iterator begin() const noexcept{
                return m;
            }
            constexpr iterator end() noexcept{
                return m+l;
            }
            constexpr const_iterator cend() const noexcept{
                return m+l;
            }
            constexpr const_iterator end() const noexcept{
                return m+l;
            }
            constexpr std::size_t size() const noexcept{
                return l;
            }
            constexpr std::size_t capacity() const noexcept{
                return c;
            }
            constexpr void shrink_to_fit(){
                if(std::size_t c2=std::bit_ceil(l);c2<c){
                    _reallocate(c2);
                }
            }
            constexpr ~bytes(){
                _deallocate();
            }
    };
}
