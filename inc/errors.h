#ifndef INCLUDE_ERRORS_H_
#define INCLUDE_ERRORS_H_

// for snprintf
#include <stdio.h>

// for NULL definition
#include <stddef.h>

// for booleans
#include <stdbool.h>

/// @brief Type definition for custom error codes
enum error_code
{
    OK = 0,
    FAIL = -1
};

/// @brief Perform a null check on a given pointer
/// @param p_arg The pointer to be checked
/// @returns True if not NULL, else false if NULL
static inline bool null_check(const void* p_arg)
{
    return (p_arg != NULL);
}

/// @brief Macro to check whether the return value from a function was OK or not. If not OK, return from the function with the error.
#define OK_OR_RETURN(err) do {\
    if (err != OK) return err;\
} while(0)\

/// @brief Buffer for log messages
extern char log_message_buffer[];

#define LOG_MESSAGE_BUFFER 1024
#define LOG_MESSAGE_BUFFER_SIZE (sizeof(char) * LOG_MESSAGE_BUFFER)

/// @brief Macro for checking whether a given pointer is NULL. If this is the case, return from the current function with the error code FAIL and write a message to the log file.
#define NULL_CHECK_RETURN(p_arg) do {\
    if (!null_check(p_arg))\
    {\
        snprintf(log_message_buffer, LOG_MESSAGE_BUFFER_SIZE, "Function %s received NULL for argument %s", __func__, #p_arg);\
        LOG_ERROR();\
        return FAIL;\
    }\
} while(0)\

/// @brief Macro for checking whether a given number is greater then the given (upper) boundary
#define CHECK_NUMBER_MAX(number, max) do {\
    if (number >= max)\
    {\
        snprintf(log_message_buffer, LOG_MESSAGE_BUFFER_SIZE, "Function %s received number-value %d for argument %s, but should be below %d", __func__, number, #number, max);\
        LOG_ERROR();\
        return FAIL;\
    }\
} while(0)\

// Define the log file if not already defined
#ifndef LOG_FILE
    #define LOG_FILE ".\\log_file.txt"
#endif

/// @brief All available log levels
enum log_level
{
    INFO=0,
    ERROR=1,
    WARNING=2,
    DEBUG=3
};

/// @brief Write a message to the log file
void to_log_file(const char* msg, int log_level);

/// @brief Macro to log info messages stored in the global buffer
#define LOG_INFO() to_log_file(log_message_buffer, INFO)

/// @brief Macro to log error messages stored in the global buffer
#define LOG_ERROR() to_log_file(log_message_buffer, ERROR)

/// @brief Macro to log warning messages stored in the global buffer
#define LOG_WARNING() to_log_file(log_message_buffer, WARNING)

/// @brief Macro to log debug messages stored in the global buffer
#define LOG_DEBUG() to_log_file(log_message_buffer, DEBUG)

#endif
