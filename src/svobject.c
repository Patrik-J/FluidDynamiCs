#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>

#include "svobject.h"
#include "errors.h"
#include "fdmath.h"


svobject_t* svobject_init(void)
{
    svobject_t* svobject = malloc(sizeof(svobject_t));
    if (svobject == NULL) return NULL;
    svobject->num_points = 0U;
    svobject->boundary_initialized = false;
    return svobject;
}

error_code_t svobject_boundary_set_all(svobject_t* svobject, uint16_t num_points, const vector2_t* boundary)
{
    OK_OR_NULL_ERROR(svobject);
    OK_OR_NULL_ERROR(boundary);
    // do not allow changes of all points if already initialized
    CHECK_SVOBJECT_INITIALIZED(svobject);
    if (num_points >= MAX_BOUNDARY_POINTS) return INVALID_ARGUMENT;
    for (uint16_t i = 0; i < num_points; i++) svobject->boundary[i] = boundary[i];
    svobject->boundary_initialized = true;
    return OK;
}

error_code_t svobject_boundary_generate(svobject_t* svobject, svobject_generator_func generator, uint16_t num_points)
{
    OK_OR_NULL_ERROR(svobject);
    CHECK_SVOBJECT_INITIALIZED(svobject);
    if (num_points >= MAX_BOUNDARY_POINTS) return INVALID_ARGUMENT;

    float angle, radius;
    float dr = 0.01;
    vector2_t point;

    for (uint16_t i = 0; i < num_points; i++)
    {
        angle = i * 360.0f/num_points;
        radius = 0.0f;
        point.x = radius;
        point.y = angle;

        // increase the radius until the boundary is reached
        while (generator(point)) point.x += dr;

        // due to overshooting in the while-loop
        point.x -= dr;

        // convert the point to cartesian
        vector2_as_cart_inpl(&point);

        // store the point
        svobject->boundary[i] = point;
    }

    svobject->num_points = num_points;
    svobject->boundary_initialized = true;

    return OK;
}

float svobject_max_width(svobject_t* svobject)
{
    if (!null_check(svobject)) return -1.0f;
    else if (!svobject->boundary_initialized) return -1.0f;

    vector2_t vec;
    float min_x = 0.0f;
    float max_x = 0.0f;

    for (uint16_t i = 0; i < svobject->num_points; i++)
    {
        vec = svobject->boundary[i];
        if (vec.x > max_x) max_x = vec.x;
        else if (vec.x < min_x) min_x = vec.x;
    }

    return max_x - min_x;
}

float svobject_max_height(svobject_t* svobject)
{
    if (!null_check(svobject)) return -1.0f;
    else if (!svobject->boundary_initialized) return -1.0f;

    vector2_t vec;
    float min_y = 0.0f;
    float max_y = 0.0f;

    for (uint16_t i = 0; i < svobject->num_points; i++)
    {
        vec = svobject->boundary[i];
        if (vec.y > max_y) max_y = vec.y;
        else if (vec.y < min_y) min_y = vec.y;
    }

    return max_y - min_y;
}

error_code_t svobject_center(svobject_t* svobject, vector2_t* center)
{
    OK_OR_NULL_ERROR(svobject);
    OK_OR_NULL_ERROR(center);
    CHECK_SVOBJECT_INITIALIZED(svobject);

    (*center).x = 0.0f;
    (*center).y = 0.0f;
    vector2_t vec;

    for (uint16_t i = 0; i < svobject->num_points; i++) vector2_add_inpl(center, &(svobject->boundary[i]));

    vector2_div_inpl(center, (float)svobject->num_points);

    return OK;
}

error_code_t svobject_rotate(svobject_t* svobject, float angle)
{
    OK_OR_NULL_ERROR(svobject);
    CHECK_SVOBJECT_INITIALIZED(svobject);

    matrix_2x2_t rotation_matrix = matrix2x2_rot(angle);

    for (uint16_t i = 0; i < svobject->num_points; i++) matrix2x2_vector2_prod_inpl(&rotation_matrix, &(svobject->boundary[i]));

    return OK;
}

error_code_t svobject_scale(svobject_t* svobject, float scale)
{
    OK_OR_NULL_ERROR(svobject);
    CHECK_SVOBJECT_INITIALIZED(svobject);

    for (uint16_t i = 0; i < svobject->num_points; i++) vector2_mult_inpl(&(svobject->boundary[i]), scale);

    return OK;
}

svobject_t* svobject_copy(svobject_t* svobject)
{
    if (!null_check(svobject)) return NULL;
    svobject_t* copy = malloc(sizeof(svobject_t));
    if (copy == NULL) return NULL;
    copy->boundary_initialized = svobject->boundary_initialized;
    copy->num_points = svobject->num_points;
    for (uint16_t i = 0; i < svobject->num_points; i++) copy->boundary[i] = svobject->boundary[i];
    return copy;
}

#define SVOBJECT_PRINT_FORMAT(svobject) (svobject), (svobject->num_points)

void svobject_print(svobject_t* svobject)
{
    if (!null_check(svobject))
    {
        printf("Given pointer to 'svobject_t'-object is NULL!\n");
        return;
    }
    printf("Scalable-Vector Object at address %p with %d boundary points.\n", SVOBJECT_PRINT_FORMAT(svobject));

}
