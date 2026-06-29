#pragma once

#include <utility>

namespace training
{

// Small single-object unique pointer for interviews/training.
// It demonstrates the core idea: one owner, automatic delete, movable but not copyable.
template <typename T>
class UniquePtr
{
public:
    constexpr UniquePtr() noexcept = default;

    explicit constexpr UniquePtr(T* ptr) noexcept : m_ptr(ptr) {}

    UniquePtr(UniquePtr const&) = delete;
    UniquePtr& operator=(UniquePtr const&) = delete;

    constexpr UniquePtr(UniquePtr&& other) noexcept : m_ptr(other.release()) {}

    constexpr UniquePtr& operator=(UniquePtr&& other) noexcept
    {
        if (this != &other)
        {
            reset(other.release());
        }

        return *this;
    }

    ~UniquePtr() noexcept { delete m_ptr; }

    constexpr T& operator*() const noexcept { return *m_ptr; }

    constexpr T* operator->() const noexcept { return m_ptr; }

    constexpr T* get() const noexcept { return m_ptr; }

    constexpr explicit operator bool() const noexcept { return m_ptr != nullptr; }

    // Gives ownership back to the caller. The caller must delete the returned pointer.
    constexpr T* release() noexcept
    {
        T* old_ptr = m_ptr;
        m_ptr = nullptr;
        return old_ptr;
    }

    // Replaces the owned pointer and deletes the old one.
    constexpr void reset(T* new_ptr = nullptr) noexcept
    {
        T* old_ptr = m_ptr;
        m_ptr = new_ptr;
        delete old_ptr;
    }

    constexpr void swap(UniquePtr& other) noexcept { std::swap(m_ptr, other.m_ptr); }

private:
    T* m_ptr = nullptr;
};

template <typename T>
constexpr void swap(UniquePtr<T>& lhs, UniquePtr<T>& rhs) noexcept
{
    lhs.swap(rhs);
}

template <typename T, typename... Args>
UniquePtr<T> makeUnique(Args&&... args)
{
    return UniquePtr<T>(new T(std::forward<Args>(args)...));
}

} // namespace training
