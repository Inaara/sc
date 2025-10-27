#ifndef MATRIX_H
#define MATRIX_H

typedef float Mat4[16];
typedef float Vec3[3];

void mat4_identity(Mat4 m);
void mat4_multiply(Mat4 result, const Mat4 a, const Mat4 b);
void mat4_perspective(Mat4 m, float fov, float aspect, float near, float far);
void mat4_look_at(Mat4 m, Vec3 eye, Vec3 center, Vec3 up);
void mat4_translate(Mat4 m, float x, float y, float z);
void mat4_rotate_y(Mat4 m, float angle);
void mat4_scale(Mat4 m, float x, float y, float z);
void vec3_cross(Vec3 result, const Vec3 a, const Vec3 b);
void vec3_normalize(Vec3 v);
float vec3_dot(const Vec3 a, const Vec3 b);
void vec3_subtract(Vec3 result, const Vec3 a, const Vec3 b);

#endif