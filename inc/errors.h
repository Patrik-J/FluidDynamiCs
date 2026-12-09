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
    NULL_ARGUMENT
} error_code_t;

/// @brief Perform a null check on a given pointer
/// @param p_arg The pointer to be checked
/// @returns True if not NULL, else false
static inline bool null_check(const void* p_arg)
{
    return (p_arg != NULL);
}

#define OK_OR_RETURN(err) do {\
    error_code_t error = err;\
    if (error != OK) return error;\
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