// for log file
#include <stdio.h>

// for timestamps
#include <time.h>

#include "errors.h"

char log_message_buffer[LOG_MESSAGE_BUFFER];

/// @brief Write a message to the log file
void to_log_file(const char* msg, int log_level)
{
    // get current timestamp
    time_t curr_time;
    time(&curr_time);
    struct tm *t = localtime(&curr_time);

    // write to file
    FILE* log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) return;

    // get the log level as a string
    const char* log_lvl;
    switch(log_level)
    {
        case INFO:
            log_lvl = "INFO";
            break;
        case ERROR:
            log_lvl = "ERROR";
            break;
        case WARNING:
            log_lvl = "WARNING";
            break;
        case DEBUG:
            log_lvl = "DEBUG";
            break;
        default:
            log_lvl = "INFO";
            break;
    }

    // write message: [HOUR:MINUTE:SECOND] LOG_LEVEL: MESSAGE
    fprintf(log_file, "[%d:%d:%d] %s: %s\n", t->tm_hour, t->tm_min, t->tm_sec, log_lvl, msg);

    // close file
    fclose(log_file);
}
