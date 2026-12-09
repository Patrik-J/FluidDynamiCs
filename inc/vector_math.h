#ifndef INCLUDE_VECTOR_MATH_H_
#define INCLUDE_VECTOR_MATH_H_

#include <stdio.h>
#include <math.h>

#include "errors.h"

/// @brief Type definition for 2-dimensional floating-point vectors [x, y]
typedef struct
{
    float x, y;
} float_vector2_t;

static const float_vector2_t ZERO_VECTOR = {
    .x = 0.0f,
    .y = 0.0f
};

/// @brief Type definition for 2 by 2 floating-point matrices   [(a, b), (c, d)]
typedef struct {
    float a, b, c, d;
} float_matrix2x2_t;

/// @brief Add 2 floating-pointer vectors
static float_vector2_t float_vector2_add(float_vector2_t vec1, float_vector2_t vec2)
{   
    return (float_vector2_t){
        vec1.x + vec2.x,
        vec1.y + vec2.y
    };
}

/// @brief Sub 2 floating-pointer vectors
static float_vector2_t float_vector2_sub(float_vector2_t vec1, float_vector2_t vec2)
{   
    return (float_vector2_t){
        vec1.x - vec2.x,
        vec1.y - vec2.y
    };
}

/// @brief Mulitply a floating-point vector with a scalar
static float_vector2_t float_vector2_scalar_multiplication(float_vector2_t vec, float f)
{
    return (float_vector2_t){
        vec.x * f, vec.y * f
    };
}

/// @brief Mulitply a floating-point vector with a scalar (in-place)
static void float_vector2_scalar_multiplication_INPLACE(float_vector2_t* vec, float f)
{
    if (!null_check(vec)) return;
    vec->x *= f;
    vec->y *= f;
}

/// @brief Mulitply a floating-point vector with a scalar
static float_vector2_t float_vector2_scalar_division(float_vector2_t vec, float f)
{
    return (float_vector2_t){
        vec.x / f, vec.y / f
    };
}

/// @brief Mulitply a floating-point vector with a scalar (in-place)
static void float_vector2_scalar_division_INPLACE(float_vector2_t* vec, float f)
{
    if (!null_check(vec)) return;
    vec->x /= f;
    vec->y /= f;
}

/// @brief Calculate the given vector-matrix product
static float_vector2_t vector_matrix_product(float_vector2_t vec, float_matrix2x2_t mat) 
{
    return (float_vector2_t){
        vec.x * mat.a + vec.y * mat.c, vec.x * mat.b + vec.y * mat.d 
    };   
}

/// @brief Calculate the given vector-matrix product (in-place!)
static void vector_matrix_product_INPLACE(float_vector2_t* vec, float_matrix2x2_t mat) 
{
    if (!null_check(vec)) return;
    *vec = vector_matrix_product(*vec, mat);
}

/// @brief Return the rotation matrix for the given angle
static float_matrix2x2_t float_matrix2x2_rotation(float angle)
{
    return (float_matrix2x2_t){
        cos(angle), -sin(angle), cos(angle), sin(angle)
    };
}

#define VECTOR2_PRINT_FORMAT(vector) (vector).x, (vector).y
#define MATRIX2x2_PRINT_FORMAT(matrix) (matrix).a, (matrix).b, (matrix).c, (matrix).d

static void float_vector2_print(float_vector2_t* vec)
{
    if (!null_check(vec)) return;
    printf("Vector: (%f, %f)\n", VECTOR2_PRINT_FORMAT(*vec));
}

static void float_matrix2x2_print(float_matrix2x2_t* mat)
{
    if (!null_check(mat)) return;
    printf("Matrix: ([%f, %f], [%f, %f])\n", MATRIX2x2_PRINT_FORMAT(*mat));
}

/// @brief Convert a vector of polar coordinates to cartesian coordinates
static float_vector2_t float_vector2_polar_to_cartesian(const float_vector2_t polar)
{
    float radius = polar.x;
    float angle = polar.y;

    return (float_vector2_t){
        radius * cos(angle), radius * sin(angle) 
    };
}

/// @brief Convert a vector of polar coordinates to cartesian coordinates (in-place manipulation!)
static void float_vector2_polar_to_cartesian_INPLACE(float_vector2_t* polar)
{
    if (!null_check(polar)) return;
    float radius = polar->x;
    float angle = polar->y;

    polar->x = radius * cos(angle);
    polar->y = radius * sin(angle);
}

/// @brief Convert a vector of cartesian coordinates to polar coordinates
static float_vector2_t float_vector2_cartesian_to_polar(const float_vector2_t cartesian)
{
    float radius = sqrt(pow(cartesian.x, 2) + pow(cartesian.y, 2));
    float angle = atan(cartesian.y/cartesian.x);

    return (float_vector2_t){
        radius, angle 
    };
}

/// @brief Convert a vector of cartesian coordinates to polar coordinates (in-place manipulation!)
static void float_vector2_cartesian_to_polar_INPLACE(float_vector2_t* cartesian)
{
    if (!null_check(cartesian)) return;

    float radius = sqrt(pow(cartesian->x, 2) + pow(cartesian->y, 2));
    float angle = atan(cartesian->y/cartesian->x);

    cartesian->x = radius;
    cartesian->y = angle;
}

#endif 