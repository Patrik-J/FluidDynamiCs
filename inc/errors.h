#ifndef INCLUDE_ERRORS_H_
#define INCLUDE_ERRORS_H_

// for NULL definition
#include <stddef.h>

// for booleans
#include <stdbool.h>

/// @brief Type definition for custom error codes
typedef enum
{
    OK = 0,
    NULL_ARGUMENT,
    INVALID_ARGUMENT,
    INVALID_OPERATION
} error_code_t;

/// @brief Perform a null check on a given pointer
/// @param p_arg The pointer to be checked
/// @returns True if not NULL, else false
static inline bool null_check(const void* p_arg)
{
    return (p_arg != NULL);
}

/// @brief Macro which returns from a function if the error code is not OK
#define OK_OR_RETURN(err) do {\
    error_code_t error = err;\
    if (error != OK) return error;\
} while(0)\

/// @brief Macro which returns from a function if the argument is NULL
#define OK_OR_NULL(p_arg) do {\
    if (!null_check(p_arg)) return;\
} while(0)\

/// @brief Macro which returns 'NULL_ARGUMENT' from a function if the argument is NULL
#define OK_OR_NULL_ERROR(p_arg) do {\
    if (!null_check(p_arg)) return NULL_ARGUMENT;\
} while(0)\

// logging will be implemented later

// /// @brief Type definition for log levels
// typedef enum
// {
//     INFO = 0,
//     WARNING,
//     ERROR,
//     DEBUG
// } log_level_t;

#endif
