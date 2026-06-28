#pragma once

#include <atomic>
#include <cstddef>
#include <utility>

namespace training
{

template <typename T> class WeakPtr;

namespace detail
{

template <typename T> struct ControlBlock
{
    std::atomic<std::size_t> m_strong_count{1};
    std::atomic<std::size_t> m_weak_count{0};
};

} // namespace detail

template <typename T> class SharedPtr
{
public:
    SharedPtr() noexcept = default;

    explicit SharedPtr(T* ptr) : m_ptr(ptr)
    {
        if (m_ptr)
        {
            try
            {
                m_control = new detail::ControlBlock<T>();
            }
            catch (...)
            {
                delete m_ptr;
                m_ptr = nullptr;
                throw;
            }
        }
    }

    SharedPtr(SharedPtr const& other) noexcept : m_ptr(other.m_ptr), m_control(other.m_control) { incrementRef(); }

    SharedPtr(SharedPtr&& other) noexcept : m_ptr(other.m_ptr), m_control(other.m_control)
    {
        other.m_ptr = nullptr;
        other.m_control = nullptr;
    }

    ~SharedPtr() { release(); }

    SharedPtr& operator=(SharedPtr const& other) noexcept
    {
        if (this != &other)
        {
            release();
            m_ptr = other.m_ptr;
            m_control = other.m_control;
            incrementRef();
        }

        return *this;
    }

    SharedPtr& operator=(SharedPtr&& other) noexcept
    {
        if (this != &other)
        {
            release();
            m_ptr = other.m_ptr;
            m_control = other.m_control;
            other.m_ptr = nullptr;
            other.m_control = nullptr;
        }

        return *this;
    }

    T& operator*() const noexcept { return *m_ptr; }

    T* operator->() const noexcept { return m_ptr; }

    explicit operator bool() const noexcept { return m_ptr != nullptr; }

    T* get() const noexcept { return m_ptr; }

    std::size_t useCount() const noexcept { return m_control ? m_control->m_strong_count.load(std::memory_order_acquire) : 0; }

    bool unique() const noexcept { return useCount() == 1; }

    void reset() noexcept
    {
        release();
        m_ptr = nullptr;
        m_control = nullptr;
    }

    void reset(T* ptr)
    {
        detail::ControlBlock<T>* control = nullptr;
        if (ptr)
        {
            try
            {
                control = new detail::ControlBlock<T>();
            }
            catch (...)
            {
                delete ptr;
                throw;
            }
        }

        release();
        m_ptr = ptr;
        m_control = control;
    }

    void swap(SharedPtr& other) noexcept
    {
        std::swap(m_ptr, other.m_ptr);
        std::swap(m_control, other.m_control);
    }

private:
    friend class WeakPtr<T>;

    SharedPtr(T* ptr, detail::ControlBlock<T>* control) noexcept : m_ptr(ptr), m_control(control) {}

    static void releaseControl(detail::ControlBlock<T>* control) noexcept
    {
        if (!control)
        {
            return;
        }

        if (control->m_strong_count.load(std::memory_order_acquire) == 0 && control->m_weak_count.load(std::memory_order_acquire) == 0)
        {
            delete control;
        }
    }

    void incrementRef() noexcept
    {
        if (m_control)
        {
            m_control->m_strong_count.fetch_add(1, std::memory_order_relaxed);
        }
    }

    void release() noexcept
    {
        if (!m_control)
        {
            return;
        }

        detail::ControlBlock<T>* control = m_control;
        T* ptr = m_ptr;

        m_ptr = nullptr;
        m_control = nullptr;

        if (control->m_strong_count.fetch_sub(1, std::memory_order_acq_rel) == 1)
        {
            delete ptr;
            releaseControl(control);
        }
    }

    T* m_ptr = nullptr;
    detail::ControlBlock<T>* m_control = nullptr;
};

template <typename T> class WeakPtr
{
public:
    WeakPtr() noexcept = default;

    WeakPtr(SharedPtr<T> const& shared) noexcept : m_ptr(shared.m_ptr), m_control(shared.m_control) { incrementRef(); }

    WeakPtr(WeakPtr const& other) noexcept : m_ptr(other.m_ptr), m_control(other.m_control) { incrementRef(); }

    WeakPtr(WeakPtr&& other) noexcept : m_ptr(other.m_ptr), m_control(other.m_control)
    {
        other.m_ptr = nullptr;
        other.m_control = nullptr;
    }

    ~WeakPtr() { release(); }

    WeakPtr& operator=(SharedPtr<T> const& shared) noexcept
    {
        release();
        m_ptr = shared.m_ptr;
        m_control = shared.m_control;
        incrementRef();
        return *this;
    }

    WeakPtr& operator=(WeakPtr const& other) noexcept
    {
        if (this != &other)
        {
            release();
            m_ptr = other.m_ptr;
            m_control = other.m_control;
            incrementRef();
        }

        return *this;
    }

    WeakPtr& operator=(WeakPtr&& other) noexcept
    {
        if (this != &other)
        {
            release();
            m_ptr = other.m_ptr;
            m_control = other.m_control;
            other.m_ptr = nullptr;
            other.m_control = nullptr;
        }

        return *this;
    }

    std::size_t useCount() const noexcept { return m_control ? m_control->m_strong_count.load(std::memory_order_acquire) : 0; }

    bool expired() const noexcept { return useCount() == 0; }

    SharedPtr<T> lock() const noexcept
    {
        if (!m_control)
        {
            return SharedPtr<T>();
        }

        std::size_t count = m_control->m_strong_count.load(std::memory_order_acquire);
        while (count != 0)
        {
            if (m_control->m_strong_count.compare_exchange_weak(count, count + 1, std::memory_order_acq_rel, std::memory_order_acquire))
            {
                return SharedPtr<T>(m_ptr, m_control);
            }
        }

        return SharedPtr<T>();
    }

    void reset() noexcept
    {
        release();
        m_ptr = nullptr;
        m_control = nullptr;
    }

    void swap(WeakPtr& other) noexcept
    {
        std::swap(m_ptr, other.m_ptr);
        std::swap(m_control, other.m_control);
    }

private:
    void incrementRef() noexcept
    {
        if (m_control)
        {
            m_control->m_weak_count.fetch_add(1, std::memory_order_relaxed);
        }
    }

    void release() noexcept
    {
        if (!m_control)
        {
            return;
        }

        detail::ControlBlock<T>* control = m_control;

        m_ptr = nullptr;
        m_control = nullptr;

        if (control->m_weak_count.fetch_sub(1, std::memory_order_acq_rel) == 1)
        {
            SharedPtr<T>::releaseControl(control);
        }
    }

    T* m_ptr = nullptr;
    detail::ControlBlock<T>* m_control = nullptr;
};

template <typename T, typename... Args> SharedPtr<T> makeShared(Args&&... args)
{
    return SharedPtr<T>(new T(std::forward<Args>(args)...));
}

} // namespace training
