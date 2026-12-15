/**
 * @file Span.hpp
 * @brief Non-owning views over contiguous element storage.
 * @details Span does not own or retain the referenced storage. The underlying
 * storage must remain alive and at the same location for the full lifetime of
 * every view that uses it.
 */

#pragma once

#include <cassert>
#include <iterator>
#include <type_traits>
#include <utility>

namespace pintor::renderer {

/**
 * @class Span
 * @brief Provides a non-owning view over a contiguous sequence of elements.
 * @tparam T Element type referenced by the view.
 * @details The view stores a pointer and element count. It is valid only while
 * the referenced storage remains alive and unmoved.
 */
template <typename T>
class Span {
public:
    /// @brief Element type referenced by the view.
    using element_type = T;
    /// @brief Type used to represent element counts and indices.
    using size_type = std::size_t;
    /// @brief Pointer type used for iteration.
    using iterator = T*;

    /// @brief Constructs an empty span.
    constexpr Span() noexcept = default;

    /**
     * @brief Constructs a span over a pointer and element count.
     * @param data Pointer to the first element, or null only when size is zero.
     * @param size Number of elements in the view.
     * @pre data must be non-null when size is nonzero.
     * @details The pointer and storage must remain alive and unmoved for the
     * lifetime of the span.
     */
    constexpr Span(T* data, size_type size) noexcept : m_data(data), m_size(size) {
        assert(data != nullptr || size == 0);
    }

    /**
     * @brief Constructs a span from a contiguous container.
     * @tparam Container Container type exposing data() and size().
     * @param container Container whose element storage is referenced.
     * @pre Container element storage must be contiguous and convertible to T.
     * @details The container's storage must remain alive and unmoved for the
     * lifetime of the span.
     */
    template <typename Container,
              typename Data = decltype(std::data(std::declval<Container&>())),
              typename = decltype(std::size(std::declval<Container&>())),
              std::enable_if_t<
                  std::is_pointer_v<Data> &&
                  std::is_convertible_v<std::remove_pointer_t<Data> (*)[], T (*)[]>, int> = 0>
    constexpr Span(Container& container) noexcept(noexcept(std::data(container)) &&
                                                   noexcept(std::size(container)))
        : Span(std::data(container), std::size(container)) {}

    /**
     * @brief Converts a span between compatible element types.
     * @tparam U Element type of the source span.
     * @param other Source span.
     * @pre U must be convertible to T as an array element type.
     */
    template <typename U,
              std::enable_if_t<std::is_convertible_v<U (*)[], T (*)[]>, int> = 0>
    constexpr Span(Span<U> other) noexcept : Span(other.data(), other.size()) {}

    /**
     * @brief Returns a pointer to the referenced element storage.
     * @return A pointer to the first element, or null for an empty span.
     */
    constexpr T* data() const noexcept { return m_data; }

    /**
     * @brief Returns the number of referenced elements.
     * @return Element count.
     */
    constexpr size_type size() const noexcept { return m_size; }

    /**
     * @brief Returns the referenced storage size in bytes.
     * @return Number of bytes occupied by all referenced elements.
     */
    constexpr size_type size_bytes() const noexcept { return m_size * sizeof(T); }

    /**
     * @brief Checks whether the span contains no elements.
     * @return True when size() is zero.
     */
    constexpr bool empty() const noexcept { return m_size == 0; }

    /**
     * @brief Accesses an element at a zero-based position.
     * @param index Position of the element.
     * @return A reference to the requested element.
     * @pre index must be less than size().
     */
    constexpr T& operator[](size_type index) const noexcept {
        assert(index < m_size);
        return m_data[index];
    }

    /**
     * @brief Returns an iterator to the first referenced element.
     * @return Pointer to the first element, or data() for an empty span.
     */
    constexpr iterator begin() const noexcept { return m_data; }

    /**
     * @brief Returns an iterator immediately after the referenced elements.
     * @return Pointer immediately after the span, or data() for an empty span.
     */
    constexpr iterator end() const noexcept { return m_size == 0 ? m_data : m_data + m_size; }

private:
    T* m_data = nullptr;
    size_type m_size = 0;
};

} // namespace pintor::renderer
