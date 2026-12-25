#include <math.h>
#include <stdio.h>

#include "fdmath.h"
#include "errors.h"

vector2_t vector2_add(vector2_t v1, vector2_t v2)
{
    return (vector2_t){
        v1.x + v2.x, v1.y + v2.y
    };
}

void vector2_add_inpl(vector2_t *v1, vector2_t *v2)
{
    OK_OR_NULL(v1);
    OK_OR_NULL(v2);
    (*v1).x += (*v2).x;
    (*v1).y += (*v2).y;
}

vector2_t vector2_sub(vector2_t v1, vector2_t v2)
{
    return (vector2_t){
        v1.x - v2.x, v1.y - v2.y
    };
}

void vector2_sub_inpl(vector2_t *v1, vector2_t *v2)
{
    OK_OR_NULL(v1);
    OK_OR_NULL(v2);
    (*v1).x -= (*v2).x;
    (*v1).y -= (*v2).y;
}

vector2_t vector2_mult(vector2_t v, float f)
{
    return (vector2_t){
        v.x * f, v.y * f
    };
}

void vector2_mult_inpl(vector2_t* v, float f)
{
    OK_OR_NULL(v);
    (*v).x *= f;
    (*v).y *= f;
}

vector2_t vector2_div(vector2_t v, float f)
{
    return (vector2_t){
        v.x / f, v.y / f
    };
}

void vector2_div_inpl(vector2_t* v, float f)
{
    OK_OR_NULL(v);
    (*v).x /= f;
    (*v).y /= f;
}

float vector2_prod(vector2_t v1, vector2_t v2)
{
    return (float)(v1.x * v2.x + v1.y * v2.y);
}

vector2_t vector2_as_polar(vector2_t v)
{
    float angle = atan2f(v.y, v.x);
    float radius = powf(powf(v.x, 2.0f) + powf(v.y, 2.0f), 0.5f);
    return (vector2_t){
        radius, angle
    };
}

void vector2_as_polar_inpl(vector2_t* v)
{
    OK_OR_NULL(v);
    *v = vector2_as_polar(*v);
}

vector2_t vector2_as_cart(vector2_t v)
{
    float radius = v.x;
    float angle = v.y;
    return (vector2_t){
        radius * cosf(angle), radius * sinf(angle)
    };
}

void vector2_as_cart_inpl(vector2_t* v)
{
    OK_OR_NULL(v);
    *v = vector2_as_cart(*v);
}

matrix_2x2_t matrix_2x2_add(matrix_2x2_t m1, matrix_2x2_t m2)
{
    return (matrix_2x2_t){
        m1.a + m2.a, m1.b + m2.b, m1.c + m2.c, m1.d + m2.d
    };
}

void matrix_2x2_add_inpl(matrix_2x2_t* m1, matrix_2x2_t* m2)
{
    OK_OR_NULL(m1);
    OK_OR_NULL(m2);
    (*m1).a += (*m2).a;
    (*m1).b += (*m2).b;
    (*m1).c += (*m2).c;
    (*m1).d += (*m2).d;
}

matrix_2x2_t matrix_2x2_sub(matrix_2x2_t m1, matrix_2x2_t m2)
{
    return (matrix_2x2_t){
        m1.a - m2.a, m1.b - m2.b, m1.c - m2.c, m1.d - m2.d
    };
}

void matrix_2x2_sub_inpl(matrix_2x2_t* m1, matrix_2x2_t* m2)
{
    OK_OR_NULL(m1);
    OK_OR_NULL(m2);
    (*m1).a -= (*m2).a;
    (*m1).b -= (*m2).b;
    (*m1).c -= (*m2).c;
    (*m1).d -= (*m2).d;
}

matrix_2x2_t matrix2x2_prod(matrix_2x2_t m1, matrix_2x2_t m2)
{
    return (matrix_2x2_t){
        m1.a * m2.a + m1.b * m2.c,
        m1.a * m2.b + m1.b * m2.d,
        m1.c * m2.a + m1.d * m2.c,
        m1.c * m2.b + m1.d * m2.d
    };
}

void matrix2x2_prod_inpl(matrix_2x2_t* m1, matrix_2x2_t* m2)
{
    OK_OR_NULL(m1);
    OK_OR_NULL(m2);
    *m1 = matrix2x2_prod(*m1, *m2);
}

vector2_t matrix2x2_vector2_prod(matrix_2x2_t m, vector2_t v)
{
    return (vector2_t){
        m.a * v.x + m.b * v.y,
        m.c * v.x + m.d * v.y
    };
}

void matrix2x2_vector2_prod_inpl(matrix_2x2_t* m, vector2_t* v)
{
    OK_OR_NULL(m);
    OK_OR_NULL(v);
    *v = matrix2x2_vector2_prod(*m, *v);
}

matrix_2x2_t matrix2x2_rot(float angle)
{
    float rad = M_PI/180.0f * angle;
    return (matrix_2x2_t){
        cosf(rad), -sinf(rad), sinf(rad), cosf(rad)
    };
}

matrix_2x2_t matrix2x2_mirror(bool mirror_x, bool mirror_y)
{
    return (matrix_2x2_t){
        mirror_x ? -1.0f : 0.0f, 0.0f, 0.0f, mirror_y ? -1.0f : 0.0f
    };
}

#define VECTOR2_PRINT_FORMAT(vec) (vec).x, (vec).y

void vector2_print(vector2_t *v)
{
    if (!null_check(v))
    {
        printf("Given pointer to 'vector2_t'-object is NULL!\n");
        return;
    }
    printf("Vector: [%f, %f]\n", VECTOR2_PRINT_FORMAT(*v));
}

#define MATRIX2x2_PRINT_FORMAT(mat) (mat).a, (mat).b, (mat).c, (mat).d

void matrix2x2_print(matrix_2x2_t *m)
{
    if (!null_check(m))
    {
        printf("Given pointer to 'matrix2x2_t'-object is NULL!\n");
        return;
    }
    printf("Matrix: ([%f, %f], [%f, %f])\n", MATRIX2x2_PRINT_FORMAT(*m));
}
