#ifndef INCLUDE_SCALABLE_VECTOR_OBJECT_H_
#define INCLUDE_SCALABLE_VECTOR_OBJECT_H_

// #include <stdlib.h>
#include <stdint.h>
// #include <string.h>
// #include <stdio.h>
#include <stdbool.h>

#include "errors.h"
#include "fdmath.h"

#define MAX_BOUNDARY_POINTS 1000
#define MIN_OBJECT_WIDTH 10.0f
#define MIN_OBJECT_HEIGHT 10.0f

/// @brief Type definition for scalable-vector objects
typedef struct
{
    /// @brief The points defining the objects boundary (in CARTESIAN COORDINATES!)
    vector2_t boundary[MAX_BOUNDARY_POINTS];

    /// @brief the number of points in the boundary
    uint16_t num_points;

    /// @brief Whether the boundary array was filled
    bool boundary_initialized;
} svobject_t;

#define CHECK_SVOBJECT_INITIALIZED(svobject) do {\
    svobject_t* obj = svobject;\
    if (!obj->boundary_initialized) return INVALID_OPERATION;\
} while(0)\

/// @brief Initialize an empty instance of a scalable-vector object
svobject_t* svobject_init(void);

/// @brief Set the boundary of the given scalable-vector object
/// @param svobject Pointer to the scalable-vector object
/// @param num_points The number of boundary points to be set
/// @param boundary The array of boundary points
/// @returns Status code of the operation
error_code_t svobject_boundary_set_all(svobject_t* svobject, uint16_t num_points, const vector2_t* boundary);

/// @brief Generator function defining an objects boundary. It receives polar coordinates and returns true if they are still within the object and false if the point is outside of the object.
typedef bool (svobject_generator_func)(vector2_t);

/// @brief Generates the boundary for a given scalable-vector object
/// @param svobject Pointer to the scalable-vector object to be used
/// @param generator The generator function defining the objects boundary
/// @param num_points The number of points to be generated in the boundary
/// @returns Status code of the operation
error_code_t svobject_boundary_generate(svobject_t* svobject, svobject_generator_func generator, uint16_t num_points);

/// @brief Calculates the maximum width (i.e. largest distance between two boundary points in x-direction) of the given object
/// @returns the width, otherwise -1.0 if the object is invalid
float svobject_max_width(svobject_t* svobject);

/// @brief Calculates the maximum height (i.e. largest distance between two boundary points in y-direction) of the given object
/// @returns the height, otherwise -1.0 if the object is invalid
float svobject_max_height(svobject_t* svobject);

/// @brief Finds the geometrical center of the given object and stores it in the given pointer
error_code_t svobject_center(svobject_t* svobject, vector2_t* center);

/// @brief Rotates the given object by a given angle
error_code_t svobject_rotate(svobject_t* svobject, float angle);

/// @brief Scales the given object by a given factor
error_code_t svobject_scale(svobject_t* svobject, float scale);

/// @brief Copy a given scalable-vector object
svobject_t* svobject_copy(svobject_t* svobject);

/// @brief Prints object info for debugging
void svobject_print(svobject_t* svobject);

// /// @brief Initialize an instance of a scalable-vector object
// /// @param num_points The number of points defining the objects boundary
// /// @param boundary The outer points defining its boundary. If NULL, the allocated array will be empty.
// /// @returns Pointer to the created scalable-vector object
// static sv_object_t* sv_object_init(uint16_t num_points, const vector2_t* boundary)
// {
//     // can only allocate memory for at least one point
//     if (num_points == 0) return NULL;


//     // allocate memory for a single sv_object_t
//     sv_object_t* sv_object = malloc(sizeof(sv_object_t));

//     // if allocation failed, return NULL
//     if (sv_object == NULL) return NULL;

//     // continue if allocation worked
//     // allocate memory for the outer points array
//     sv_object->boundary = malloc(sizeof(float_vector2_t) * num_points);

//     // if allocation failed, free the reserved memory and return NULL
//     if (sv_object->boundary == NULL) {
//         free(sv_object->boundary);
//         free(sv_object);
//         return NULL;
//     }

//     // set the struct parameters
//     sv_object->num_points = num_points;
//     sv_object->boundary_initialized = false;

//     // if boundary is not NULL, then assume that it is an array of float_vector2_t with num_points elements and use it as the boundary
//     if (null_check(boundary))
//     {
//         memcpy(sv_object->boundary, boundary, sizeof(float_vector2_t) * num_points);
//         sv_object->boundary_initialized = true;
//     }

//     return sv_object;
// }

// static void sv_object_pop(sv_object_t* sv_object)
// {
//     if (!null_check(sv_object)) return;

//     free(sv_object->boundary);
//     free(sv_object);
// }

// /// @brief Set a single boundary-point of a scalable-vector object
// /// @param p_sv_object Pointer to the scalable-vector object to be used
// /// @param idx The idx of the point to be set
// /// @param point The new point to be used
// static void sv_object_set_point(sv_object_t* p_sv_object, uint16_t idx, const float_vector2_t point)
// {
//     if (!null_check(p_sv_object)) return;
//     else if (idx >= p_sv_object->num_points) return;
//     p_sv_object->boundary[idx] = point;
//     return;
// }

// /// @brief Get a single boundary point of a scalable-vector object
// /// @param p_sv_object Pointer to the scalable-vector object to be used
// /// @param idx The index of the point to be returned
// /// @returns Pointer to the point
// static float_vector2_t* sv_object_get_p_point(sv_object_t* p_sv_object, uint16_t idx)
// {
//     if (!null_check(p_sv_object)) return NULL;
//     if (idx >= p_sv_object->num_points) return NULL;
//     return &p_sv_object->boundary[idx];
// }

// /// @brief Get a single boundary point of a scalable-vector object
// /// @param p_sv_object Pointer to the scalable-vector object to be used
// /// @param idx The index of the point to be returned
// /// @returns copy of the point
// static float_vector2_t sv_object_get_point(sv_object_t* p_sv_object, uint16_t idx)
// {
//     if (!null_check(p_sv_object)) return ZERO_VECTOR;
//     if (idx >= p_sv_object->num_points) return ZERO_VECTOR;
//     return p_sv_object->boundary[idx];
// }

// /// @brief Generator function defining an objects boundary. It receives polar coordinates and returns 1 if they are still within the object and 0 if the point is outside of the object.
// typedef uint8_t (object_generator_func)(float_vector2_t);

// /// @brief Generate a SV object using a generator defining its boundary
// /// @param generator The function defining the objects boundary
// /// @param num_points The number of points to be used in the boundary
// /// @returns Pointer to the generated scalable-vector object
// static sv_object_t* sv_object_generate(object_generator_func generator, uint16_t num_points)
// {
//     // initialize the object
//     sv_object_t* sv_object = sv_object_init(num_points, NULL);
//     if (sv_object == NULL) return NULL;

//     // iterate across each angle and radius to get the boundary
//     float step = 0.01f;
//     float_vector2_t point;

//     for (uint16_t i = 0; i < num_points; i++) {
//         // current angle
//         point.y = i * 360.0f/num_points;

//         // radius
//         point.x = 0.0f;

//         // adjust the radius until the boundary is reached
//         while (generator(point) == 1) point.x += step;
//         point.x -= step;    // remove one step due to overshooting in the 'while'-loop

//         // convert the polar coordinates to cartesian coordinates
//         float_vector2_polar_to_cartesian_INPLACE(&point);

//         // store the cartesian coordinates
//         sv_object_set_point(sv_object, i, point);
//     }
//     sv_object->boundary_initialized = true;
//     return sv_object;
// }

// /// @brief Get the maximum width of the given scalable-vector object
// static float sv_object_max_width(sv_object_t* p_sv_object)
// {
//     if (!null_check(p_sv_object)) return -1.0f;
//     else if (!p_sv_object->boundary_initialized) return -1.0f;

//     // get a first point
//     float_vector2_t* init = sv_object_get_p_point(p_sv_object, 0);
//     if (!null_check(init)) return -1.0f;

//     // store some first data
//     float min_x = init->x;
//     float max_x = init->x;

//     for (uint16_t i = 0; i < p_sv_object->num_points; i++) {
//         // get the point
//         float_vector2_t* v = sv_object_get_p_point(p_sv_object, 0);

//         // null check
//         if (!null_check(v)) return -1.0f;

//         if (v->x > max_x) max_x = v->x;
//         else if (v->x < min_x) min_x = v->x;
//     }

//     return max_x - min_x;
// }

// /// @brief Get the maximum height of the given scalable-vector object
// static float sv_object_max_height(sv_object_t* p_sv_object)
// {
//     if (!null_check(p_sv_object)) return -1.0f;
//     else if (!p_sv_object->boundary_initialized) return -1.0f;

//     float_vector2_t* init = sv_object_get_p_point(p_sv_object, 0);
//     if (!null_check(init)) return -1.0f;

//     float min_y = init->y;
//     float max_y = init->y;

//     for (uint16_t i = 0; i < p_sv_object->num_points; i++) {
//         // get the point
//         float_vector2_t* v = sv_object_get_p_point(p_sv_object, 0);

//         // null check
//         if (!null_check(v)) return -1.0f;

//         if (v->y > max_y) max_y = v->y;
//         else if (v->y < min_y) min_y = v->y;
//     }

//     return max_y - min_y;
// }

// /// @brief Get the geometric center of the object
// static float_vector2_t sv_object_get_center_point(sv_object_t* sv_object)
// {
//     if (!null_check(sv_object)) return ZERO_VECTOR;
//     else if (!sv_object->boundary_initialized) return ZERO_VECTOR;

//     float_vector2_t center = sv_object_get_point(sv_object, 0);

//     for (uint16_t i = 1; i < sv_object->num_points; i++) {
//         // get the next vector
//         float_vector2_t* vec = sv_object_get_p_point(sv_object, i);

//         // add to sum
//         center = float_vector2_add(center, *vec);
//     }

//     float_vector2_scalar_division_INPLACE(&center, sv_object->num_points);

//     return center;
// }

// /// @brief Rotate the given scalable-vector object by an arbitrary angle
// static void sv_object_rotate(sv_object_t* sv_object, float angle)
// {
//     if (!null_check(sv_object)) return;
//     else if (!sv_object->boundary_initialized) return;

//     float_matrix2x2_t rotation_matrix = float_matrix2x2_rotation(angle);

//     for (uint16_t i = 0; i < sv_object->num_points; i++) {
//         // get the point
//         float_vector2_t* v = sv_object_get_p_point(sv_object, i);

//         // matrix multiplication
//         vector_matrix_product_INPLACE(v, rotation_matrix);
//     }
// }

// /// @brief Scale the given scalable-vector object by an arbitrary factor (>= 0.1!)
// static void sv_object_scale(sv_object_t* sv_object, float scale)
// {
//     if (!null_check(sv_object)) return;
//     else if (!sv_object->boundary_initialized) return;
//     else if (scale <= 0.1f) return;

//     for (uint16_t i = 0; i < sv_object->num_points; i++) {
//         // get the point
//         float_vector2_t* v = sv_object_get_p_point(sv_object, i);

//         // in-place conversion to polar
//         float_vector2_cartesian_to_polar_INPLACE(v);

//         // scaling radius
//         v->x *= scale;

//         // in-place conversion to cartesian
//         float_vector2_polar_to_cartesian_INPLACE(v);
//     }
// }

// static void sv_object_print(sv_object_t* sv_object)
// {
//     if (!null_check(sv_object)) return;
//     printf("Scalable-Vector Object at address %p with %d boundary points.\n", sv_object, sv_object->num_points);
// }

#endif
