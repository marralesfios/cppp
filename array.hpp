#pragma once
#include<cstddef>
#include<utility>
#include<ranges>
#include<memory>
#include"memory.hpp"
namespace cppp{
    struct default_construct_t{} constexpr inline default_construct;
    template<typename T>
    class fixed_array{
        T* buf;
        std::size_t len;
        constexpr void _destroy() noexcept{
            if(buf){
                std::destroy_n(buf,len);
                std::allocator<T>().deallocate(buf,len);
            }
        }
        public:
            template<std::ranges::sized_range R>
            constexpr fixed_array(std::from_range_t,R&& ran) : buf(std::allocator<T>().allocate(std::ranges::size(ran))), len(std::ranges::size(ran)){
                try{
                    std::uninitialized_copy(std::ranges::begin(ran),std::ranges::end(ran),buf);
                }catch(...){
                    std::allocator<T>().deallocate(buf,len);
                    throw;
                }
            }
            constexpr fixed_array(std::initializer_list<T> il) : fixed_array(std::from_range,il){}
            constexpr fixed_array(uninitialized_memory<T>&& mem) noexcept : buf(mem.release()), len(mem.size()){}
            constexpr fixed_array(std::size_t sz) : buf(std::allocator<T>().allocate(sz)), len(sz){
                try{
                    std::uninitialized_value_construct_n(buf,len);
                }catch(...){
                    std::allocator<T>().deallocate(buf,len);
                    throw;
                }
            }
            constexpr fixed_array(std::size_t sz,default_construct_t) : buf(std::allocator<T>().allocate(sz)), len(sz){
                try{
                    std::uninitialized_default_construct_n(buf,len);
                }catch(...){
                    std::allocator<T>().deallocate(buf,len);
                    throw;
                }
            }
            fixed_array(const fixed_array& other) : fixed_array(std::from_range,other){}
            constexpr fixed_array(fixed_array&& other) noexcept : buf(std::exchange(other.buf,nullptr)), len(other.len){}
            fixed_array& operator=(const fixed_array& other){
                uninitialized_memory<T> alloc{other.size()};
                std::uninitialized_copy_n(other.begin(),other.size(),alloc.get());
                _destroy();
                buf = alloc.release();
                len = other.len;
                return *this;
            }
            constexpr fixed_array& operator=(fixed_array&& other) noexcept{
                T* tmp = std::exchange(other.buf,nullptr);
                _destroy();
                buf = tmp;
                len = other.len;
                return *this;
            }
            constexpr T& operator[](std::size_t i) noexcept{
                return buf[i];
            }
            constexpr const T& operator[](std::size_t i) const noexcept{
                return buf[i];
            }
            constexpr T* data() noexcept{
                return buf;
            }
            constexpr const T* data() const noexcept{
                return buf;
            }
            constexpr std::size_t size() const noexcept{
                return len;
            }
            constexpr bool empty() const noexcept{
                return !len;
            }
            using iterator = T*;
            using const_iterator = const T*;
            constexpr T* begin() noexcept{
                return buf;
            }
            constexpr const T* begin() const noexcept{
                return buf;
            }
            constexpr T* end() noexcept{
                return buf+len;
            }
            constexpr const T* end() const noexcept{
                return buf+len;
            }
            constexpr ~fixed_array(){
                _destroy();
            }
    };
}
