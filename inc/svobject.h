#ifndef INCLUDE_SCALABLE_VECTOR_OBJECT_H_
#define INCLUDE_SCALABLE_VECTOR_OBJECT_H_

#include <stdint.h>
#include <stdbool.h>

#include "errors.h"
#include "fdmath.h"

#define MAX_BOUNDARY_POINTS 1024
#define MIN_OBJECT_WIDTH 10.0f
#define MIN_OBJECT_HEIGHT 10.0f
#define MIN_SCALE 0.2f
#define MAX_SCALE 2.0f

/// @brief Type definition for scalable-vector objects
typedef struct
{
    /// @brief The points defining the objects boundary (in CARTESIAN COORDINATES!)
    vector2_t boundary[MAX_BOUNDARY_POINTS];

    /// @brief the number of points in the boundary
    uint16_t num_points;

    /// @brief Whether the boundary array was filled
    bool boundary_initialized;

    /// @brief The angle rotation to be applied to the boundary
    float angle;

    /// @brief The scaling to be applied to the boundary
    float scale;

} svobject_t;

#define CHECK_SVOBJECT_INITIALIZED(svobject) do {\
    if (!svobject->boundary_initialized)\
    {\
        snprintf(log_message_buffer, LOG_MESSAGE_BUFFER_SIZE, "Function %s received svobject with un-initialized boundary", __func__);\
        LOG_ERROR();\
        return FAIL;\
    }\
} while(0)\

/// @brief Initialize an empty instance of a scalable-vector object
svobject_t* svobject_init(void);

/// @brief Set the boundary of the given scalable-vector object
/// @param svobject Pointer to the scalable-vector object
/// @param num_points The number of boundary points to be set
/// @param boundary The array of boundary points
/// @returns Status code of the operation
int svobject_boundary_set_all(svobject_t* svobject, uint16_t num_points, const vector2_t* boundary);

/// @brief Generator function defining an objects boundary. It receives polar coordinates and returns true if they are still within the object and false if the point is outside of the object.
typedef bool (svobject_generator_func)(vector2_t);

/// @brief Generates the boundary for a given scalable-vector object
/// @param svobject Pointer to the scalable-vector object to be used
/// @param generator The generator function defining the objects boundary
/// @param num_points The number of points to be generated in the boundary
/// @returns Status code of the operation
int svobject_boundary_generate(svobject_t* svobject, svobject_generator_func generator, uint16_t num_points);

/// @brief Calculates the maximum width (i.e. largest distance between two boundary points in x-direction) of the given object
/// @returns the width, otherwise -1.0 if the object is invalid
float svobject_max_width(svobject_t* svobject);

/// @brief Calculates the maximum height (i.e. largest distance between two boundary points in y-direction) of the given object
/// @returns the height, otherwise -1.0 if the object is invalid
float svobject_max_height(svobject_t* svobject);

/// @brief Finds the geometrical center of the given object and stores it in the given pointer
int svobject_center(svobject_t* svobject, vector2_t* center);

/// @brief Rotates the given object by a given angle
int svobject_rotate(svobject_t* svobject, float angle);

/// @brief Scales the given object by a given factor
int svobject_scale(svobject_t* svobject, float scale);

/// @brief Copy a given scalable-vector object
svobject_t* svobject_copy(svobject_t* svobject);

/// @brief Prints object info for debugging
void svobject_print(svobject_t* svobject);

#endif
