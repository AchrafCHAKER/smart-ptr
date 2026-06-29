#pragma once

#include <cstddef>
#include <type_traits>
#include <utility>

// Default deleter used by UniquePtr<T>.
// It intentionally mirrors std::default_delete for single objects.
template <typename T>
struct DefaultDeleter
{
    constexpr DefaultDeleter() noexcept = default;

    template <typename U>
        requires std::is_convertible_v<U*, T*>
    constexpr DefaultDeleter(DefaultDeleter<U> const&) noexcept;

    void operator()(T* ptr) const noexcept;
};

// UniquePtr owns one dynamically allocated object.
// It is move-only: ownership can be transferred, but never copied.
template <typename T, typename Deleter = DefaultDeleter<T>>
class UniquePtr
{
    static_assert(!std::is_array_v<T>, "UniquePtr<T> manages single objects only; arrays need a separate specialization");

public:
    using pointer = T*;
    using element_type = T;
    using deleter_type = Deleter;

    constexpr UniquePtr() noexcept;
    constexpr UniquePtr(std::nullptr_t) noexcept;
    explicit constexpr UniquePtr(pointer ptr) noexcept;
    constexpr UniquePtr(pointer ptr, deleter_type const& deleter) noexcept;
    constexpr UniquePtr(pointer ptr, deleter_type&& deleter) noexcept;

    UniquePtr(UniquePtr const&) = delete;
    UniquePtr& operator=(UniquePtr const&) = delete;

    constexpr UniquePtr(UniquePtr&& other) noexcept(std::is_nothrow_move_constructible_v<deleter_type>);

    constexpr UniquePtr& operator=(UniquePtr&& other) noexcept(std::is_nothrow_move_assignable_v<deleter_type>);

    constexpr UniquePtr& operator=(std::nullptr_t) noexcept;

    ~UniquePtr() noexcept;

    constexpr element_type& operator*() const noexcept;
    constexpr pointer operator->() const noexcept;

    constexpr pointer get() const noexcept;

    constexpr deleter_type& getDeleter() noexcept;
    constexpr deleter_type const& getDeleter() const noexcept;

    constexpr explicit operator bool() const noexcept;

    constexpr pointer release() noexcept;
    constexpr void reset(pointer new_ptr = nullptr) noexcept;

    constexpr void swap(UniquePtr& other) noexcept(std::is_nothrow_swappable_v<deleter_type>);

private:
    pointer m_ptr;

    // Empty deleters take no storage in C++20 and later, matching unique_ptr's
    // usual zero-overhead behavior for the default deleter.
    [[no_unique_address]] deleter_type m_deleter;
};

template <typename T, typename Deleter>
constexpr void swap(UniquePtr<T, Deleter>& lhs, UniquePtr<T, Deleter>& rhs) noexcept(noexcept(lhs.swap(rhs)));

template <typename T, typename... Args>
UniquePtr<T> makeUnique(Args&&... args);

template <typename T>
template <typename U>
    requires std::is_convertible_v<U*, T*>
constexpr DefaultDeleter<T>::DefaultDeleter(DefaultDeleter<U> const&) noexcept
{
}

template <typename T>
void DefaultDeleter<T>::operator()(T* ptr) const noexcept
{
    // Deleting an incomplete type is almost always a bug; std implementations
    // commonly guard this at compile time too.
    static_assert(sizeof(T) > 0, "Cannot delete an incomplete type");
    delete ptr;
}

template <typename T, typename Deleter>
constexpr UniquePtr<T, Deleter>::UniquePtr() noexcept : m_ptr(nullptr), m_deleter()
{
}

template <typename T, typename Deleter>
constexpr UniquePtr<T, Deleter>::UniquePtr(std::nullptr_t) noexcept : UniquePtr()
{
}

template <typename T, typename Deleter>
constexpr UniquePtr<T, Deleter>::UniquePtr(pointer ptr) noexcept : m_ptr(ptr), m_deleter()
{
}

template <typename T, typename Deleter>
constexpr UniquePtr<T, Deleter>::UniquePtr(pointer ptr, deleter_type const& deleter) noexcept : m_ptr(ptr), m_deleter(deleter)
{
}

template <typename T, typename Deleter>
constexpr UniquePtr<T, Deleter>::UniquePtr(pointer ptr, deleter_type&& deleter) noexcept : m_ptr(ptr), m_deleter(std::move(deleter))
{
}

template <typename T, typename Deleter>
constexpr UniquePtr<T, Deleter>::UniquePtr(UniquePtr&& other) noexcept(std::is_nothrow_move_constructible_v<deleter_type>) : m_ptr(other.release()), m_deleter(std::move(other.m_deleter))
{
}

template <typename T, typename Deleter>
constexpr UniquePtr<T, Deleter>& UniquePtr<T, Deleter>::operator=(UniquePtr&& other) noexcept(std::is_nothrow_move_assignable_v<deleter_type>)
{
    if (this != &other)
    {
        reset(other.release());
        m_deleter = std::move(other.m_deleter);
    }

    return *this;
}

template <typename T, typename Deleter>
constexpr UniquePtr<T, Deleter>& UniquePtr<T, Deleter>::operator=(std::nullptr_t) noexcept
{
    reset();
    return *this;
}

template <typename T, typename Deleter>
UniquePtr<T, Deleter>::~UniquePtr() noexcept
{
    reset();
}

template <typename T, typename Deleter>
constexpr typename UniquePtr<T, Deleter>::element_type& UniquePtr<T, Deleter>::operator*() const noexcept
{
    return *m_ptr;
}

template <typename T, typename Deleter>
constexpr typename UniquePtr<T, Deleter>::pointer UniquePtr<T, Deleter>::operator->() const noexcept
{
    return m_ptr;
}

template <typename T, typename Deleter>
constexpr typename UniquePtr<T, Deleter>::pointer UniquePtr<T, Deleter>::get() const noexcept
{
    return m_ptr;
}

template <typename T, typename Deleter>
constexpr typename UniquePtr<T, Deleter>::deleter_type& UniquePtr<T, Deleter>::getDeleter() noexcept
{
    return m_deleter;
}

template <typename T, typename Deleter>
constexpr typename UniquePtr<T, Deleter>::deleter_type const& UniquePtr<T, Deleter>::getDeleter() const noexcept
{
    return m_deleter;
}

template <typename T, typename Deleter>
constexpr UniquePtr<T, Deleter>::operator bool() const noexcept
{
    return m_ptr != nullptr;
}

template <typename T, typename Deleter>
constexpr typename UniquePtr<T, Deleter>::pointer UniquePtr<T, Deleter>::release() noexcept
{
    pointer old_ptr = m_ptr;
    m_ptr = nullptr;
    return old_ptr;
}

template <typename T, typename Deleter>
constexpr void UniquePtr<T, Deleter>::reset(pointer new_ptr) noexcept
{
    pointer old_ptr = m_ptr;
    m_ptr = new_ptr;

    if (old_ptr != nullptr)
    {
        m_deleter(old_ptr);
    }
}

template <typename T, typename Deleter>
constexpr void UniquePtr<T, Deleter>::swap(UniquePtr& other) noexcept(std::is_nothrow_swappable_v<deleter_type>)
{
    using std::swap;
    swap(m_ptr, other.m_ptr);
    swap(m_deleter, other.m_deleter);
}

template <typename T, typename Deleter>
constexpr void swap(UniquePtr<T, Deleter>& lhs, UniquePtr<T, Deleter>& rhs) noexcept(noexcept(lhs.swap(rhs)))
{
    lhs.swap(rhs);
}

template <typename T, typename... Args>
UniquePtr<T> makeUnique(Args&&... args)
{
    return UniquePtr<T>(new T(std::forward<Args>(args)...));
}
