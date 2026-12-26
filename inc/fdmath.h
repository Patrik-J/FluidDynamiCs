#ifndef INCLUDE_FLUID_DYNAMICS_MATH_H_
#define INCLUDE_FLUID_DYNAMICS_MATH_H_

#include <stdbool.h>

/// @brief two-dimensional floating-point vector [x, y]
typedef struct
{
    float x, y;
} vector2_t;

/// @brief two-dimensional floating-point matrix [(a, b), (c, d)]
typedef struct
{
    float a, b, c, d;
} matrix_2x2_t;

/// @brief Calculate the addition of two vectors
/// @returns v1 + v2
vector2_t vector2_add(vector2_t v1, vector2_t v2);

/// @brief Inplace addition of the given vectors (result stored in v1)
/// @returns Error code
int vector2_add_inpl(vector2_t* v1, vector2_t* v2);

/// @brief Calculate the subtraction of two vectors
/// @returns v1 - v2
vector2_t vector2_sub(vector2_t v1, vector2_t v2);

/// @brief Inplace subtraction of the given vectors (result stored in v1)
/// @returns Error code
int vector2_sub_inpl(vector2_t* v1, vector2_t* v2);

/// @brief Multiply the given vector by a floating-point
/// @returns v * f
vector2_t vector2_mult(vector2_t v, float f);

/// @brief Inplace multiplication of the given vector by a floating-point
/// @returns Error code
int vector2_mult_inpl(vector2_t* v, float f);

/// @brief Divide the given vector by a floating-point
/// @returns v / f
vector2_t vector2_div(vector2_t v, float f);

/// @brief Inplace division of the given vector by a floating-point
/// @returns Error code
int vector2_div_inpl(vector2_t* v, float f);

/// @brief Calculate the scalar product of two vectors
/// @returns Scalar product of v1 and v2
float vector2_prod(vector2_t v1, vector2_t v2);

/// @brief Converts the given vector into polar coordinates
vector2_t vector2_as_polar(vector2_t v);

/// @brief Converts the given vector (inplace!) into polar coordinates
/// @returns Error code
int vector2_as_polar_inpl(vector2_t* v);

/// @brief Converts the given vector into cartesian coordinates
vector2_t vector2_as_cart(vector2_t v);

/// @brief Converts the given vector (inplace!) into cartesian coordinates
/// @returns Error code
int vector2_as_cart_inpl(vector2_t* v);

/// @brief Add two 2x2 matrices
/// @returns m1 + m2
matrix_2x2_t matrix_2x2_add(matrix_2x2_t m1, matrix_2x2_t m2);

/// @brief Add two 2x2 matrices (store result in m1)
/// @returns Error code
int matrix_2x2_add_inpl(matrix_2x2_t* m1, matrix_2x2_t* m2);

/// @brief Subtract two 2x2 matrices
/// @returns m1 - m2
matrix_2x2_t matrix_2x2_sub(matrix_2x2_t m1, matrix_2x2_t m2);

/// @brief Subtract two 2x2 matrices (store result in m1)
/// @returns Error code
int matrix_2x2_sub_inpl(matrix_2x2_t* m1, matrix_2x2_t* m2);

/// @brief Multiply two 2x2 matrices
/// @returns Matrix product of m1 and m2
matrix_2x2_t matrix2x2_prod(matrix_2x2_t m1, matrix_2x2_t m2);

/// @brief Multiply two 2x2 matrices (store result in m1)
/// @returns Error code
int matrix2x2_prod_inpl(matrix_2x2_t* m1, matrix_2x2_t* m2);

/// @brief Calculates the matrix-vector product of m and v
/// @returns m * v
vector2_t matrix2x2_vector2_prod(matrix_2x2_t m, vector2_t v);

/// @brief Calculates the matrix-vector product of m and v inplace, i.e. stores the result directly in v
/// @returns Error code
int matrix2x2_vector2_prod_inpl(matrix_2x2_t* m, vector2_t* v);

/// @brief Calculates the rotation matrix from a given angle
matrix_2x2_t matrix2x2_rot(float angle);

/// @brief Calculates the matrix used to mirror vectors
/// @param mirror_x if true, the x component will be mirrored
/// @param mirror_y if true, the y component will be mirrored
/// @returns matrix used for mirror operations
matrix_2x2_t matrix2x2_mirror(bool mirror_x, bool mirror_y);

/// @brief Debugging function used to print a vector-object
void vector2_print(vector2_t* v);

/// @brief Debugging function used to print a matrix-object
void matrix2x2_print(matrix_2x2_t* m);

#endif
