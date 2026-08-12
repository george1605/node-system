#pragma once
#include <atomic>
#include <cstddef>
#include <concepts>
#include <utility>

// cursed but i don't care rlly
template<class T>
requires std::derived_from<T, Node>

class RefCounted : public T {
protected:
    ~RefCounted() = default;
private:
    std::atomic<std::size_t> refCount;
public:
    RefCounted() : refCount(1) {}

    void addRef() { refCount.fetch_add(1, std::memory_order_relaxed); }
    void release() {
        if (refCount.fetch_sub(1, std::memory_order_acq_rel) == 1) {
            delete this;
        }
    }

    T& get() { return *this; }
    T& acquire() {
        addRef();
        return static_cast<T&>(*this);
    }
};

template<typename U, typename V, std::size_t Alignment = 64>
struct PreventFalseSharing {
    alignas(Alignment) U first;
    alignas(Alignment) V second;

    PreventFalseSharing() : first(), second() {}
    PreventFalseSharing(U u, V v) : first(u), second(v) {}

    std::pair<U, V> get() const {
        return std::make_pair(first, second);
    }
};