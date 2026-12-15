/**
 * @file Result.hpp
 * @brief Lightweight result types for recoverable operations.
 * @details Result<T> and VoidResult represent success or failure without
 * exceptions. Exceptions are reserved for programmer errors and debug asserts.
 */

#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <utility>
#include <variant>

namespace pintor::renderer {

/**
 * @enum ErrorCode
 * @brief Identifies a recoverable renderer operation failure.
 */
enum class ErrorCode : std::uint32_t {
    /// @brief An unspecified error.
    Unknown = 0,
    /// @brief Device creation failed.
    DeviceCreationFailed,
    /// @brief The selected graphics backend is unsupported.
    UnsupportedBackend,
    /// @brief The requested renderer feature is unsupported.
    UnsupportedFeature,
    /// @brief Shader compilation failed.
    ShaderCompilationFailed,
    /// @brief Resource allocation failed.
    ResourceAllocationFailed,
    /// @brief The supplied resource handle is invalid.
    InvalidHandle,
    /// @brief An argument or operation state is invalid.
    InvalidArgument,
    /// @brief Memory could not be allocated.
    OutOfMemory,
    /// @brief The swapchain has been lost and requires recreation.
    SwapchainLost,
    /// @brief A requested file could not be found.
    FileNotFound,
};

/**
 * @struct Error
 * @brief Describes a recoverable renderer operation failure.
 */
struct Error {
    /// @brief Categorizes the failure.
    ErrorCode code = ErrorCode::Unknown;
    /// @brief Provides additional human-readable failure information.
    std::string message;

    /// @brief Constructs an unspecified error.
    Error() = default;

    /**
     * @brief Constructs an error with a code and message.
     * @param c Error category.
     * @param msg Additional failure details.
     */
    Error(ErrorCode c, std::string msg) : code(c), message(std::move(msg)) {}
};

/**
 * @class Result
 * @brief Stores either a successful value or an Error.
 * @tparam T Type returned by a successful operation.
 * @details Result mirrors the shape of the Python renderer result type so
 * error handling reads consistently across supported language bindings.
 */
template <typename T>
class Result {
public:
    /**
     * @brief Constructs a successful result.
     * @param value Successful operation value.
     */
    Result(T value) : m_storage(std::move(value)) {}

    /**
     * @brief Constructs a failed result.
     * @param error Operation failure.
     */
    Result(Error error) : m_storage(std::move(error)) {}

    /**
     * @brief Checks whether the result contains a successful value.
     * @return True when the result is successful.
     */
    bool IsOk() const noexcept { return std::holds_alternative<T>(m_storage); }

    /**
     * @brief Checks whether the result contains an error.
     * @return True when the result is failed.
     */
    bool IsError() const noexcept { return std::holds_alternative<Error>(m_storage); }

    /**
     * @brief Checks whether the result is successful.
     * @return True when the result contains a value.
     */
    explicit operator bool() const noexcept { return IsOk(); }

    /**
     * @brief Accesses the successful value from a const lvalue result.
     * @return The stored value.
     * @pre IsOk() must be true.
     */
    const T& Value() const& { return std::get<T>(m_storage); }

    /**
     * @brief Accesses the successful value from a mutable lvalue result.
     * @return The stored value.
     * @pre IsOk() must be true.
     */
    T& Value() & { return std::get<T>(m_storage); }

    /**
     * @brief Moves the successful value out of an rvalue result.
     * @return The stored value.
     * @pre IsOk() must be true.
     */
    T&& Value() && { return std::get<T>(std::move(m_storage)); }

    /**
     * @brief Accesses the stored error from a const lvalue result.
     * @return The stored error.
     * @pre IsError() must be true.
     */
    const Error& Err() const& { return std::get<Error>(m_storage); }

    /**
     * @brief Returns the successful value or a fallback.
     * @param fallback Value returned when the result is failed.
     * @return The stored value when successful, otherwise fallback.
     */
    T ValueOr(T fallback) const& {
        return IsOk() ? Value() : fallback;
    }

private:
    std::variant<T, Error> m_storage;
};

/**
 * @class VoidResult
 * @brief Represents success or failure without a successful payload.
 */
class VoidResult {
public:
    /// @brief Constructs a successful void result.
    VoidResult() = default;

    /**
     * @brief Constructs a failed void result.
     * @param error Operation failure.
     */
    VoidResult(Error error) : m_error(std::move(error)) {}

    /**
     * @brief Checks whether the operation succeeded.
     * @return True when no error is stored.
     */
    bool IsOk() const noexcept { return !m_error.has_value(); }

    /**
     * @brief Checks whether the operation failed.
     * @return True when an error is stored.
     */
    bool IsError() const noexcept { return m_error.has_value(); }

    /**
     * @brief Checks whether the operation succeeded.
     * @return True when no error is stored.
     */
    explicit operator bool() const noexcept { return IsOk(); }

    /**
     * @brief Accesses the stored error.
     * @return The stored error.
     * @pre IsError() must be true.
     */
    const Error& Err() const& { return *m_error; }

private:
    std::optional<Error> m_error;
};

} // namespace pintor::renderer
