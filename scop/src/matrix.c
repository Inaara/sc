#include "matrix.h"
#include <string.h>
#include <math.h>

void mat4_identity(Mat4 m) {
    memset(m, 0, sizeof(Mat4));
    m[0] = m[5] = m[10] = m[15] = 1.0f;
}

void mat4_multiply(Mat4 result, const Mat4 a, const Mat4 b) {
    Mat4 temp;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            temp[i * 4 + j] = 0;
            for (int k = 0; k < 4; k++) {
                temp[i * 4 + j] += a[k * 4 + j] * b[i * 4 + k];
            }
        }
    }
    memcpy(result, temp, sizeof(Mat4));
}

void mat4_perspective(Mat4 m, float fov, float aspect, float near, float far) {
    float f = 1.0f / tanf(fov * 0.5f);
    memset(m, 0, sizeof(Mat4));
    m[0] = f / aspect;
    m[5] = f;
    m[10] = (far + near) / (near - far);
    m[11] = -1.0f;
    m[14] = (2.0f * far * near) / (near - far);
}

void mat4_look_at(Mat4 m, Vec3 eye, Vec3 center, Vec3 up) {
    Vec3 f, s, u;
    vec3_subtract(f, center, eye);
    vec3_normalize(f);
    vec3_cross(s, f, up);
    vec3_normalize(s);
    vec3_cross(u, s, f);
    
    mat4_identity(m);
    m[0] = s[0]; m[4] = s[1]; m[8] = s[2];
    m[1] = u[0]; m[5] = u[1]; m[9] = u[2];
    m[2] = -f[0]; m[6] = -f[1]; m[10] = -f[2];
    m[12] = -vec3_dot(s, eye);
    m[13] = -vec3_dot(u, eye);
    m[14] = vec3_dot(f, eye);
}

void mat4_translate(Mat4 m, float x, float y, float z) {
    Mat4 t;
    mat4_identity(t);
    t[12] = x;
    t[13] = y;
    t[14] = z;
    mat4_multiply(m, m, t);
}

void mat4_rotate_y(Mat4 m, float angle) {
    Mat4 r;
    mat4_identity(r);
    float c = cosf(angle);
    float s = sinf(angle);
    r[0] = c; r[8] = s;
    r[2] = -s; r[10] = c;
    mat4_multiply(m, m, r);
}

void mat4_scale(Mat4 m, float x, float y, float z) {
    Mat4 s;
    mat4_identity(s);
    s[0] = x;
    s[5] = y;
    s[10] = z;
    mat4_multiply(m, m, s);
}

void vec3_cross(Vec3 result, const Vec3 a, const Vec3 b) {
    result[0] = a[1] * b[2] - a[2] * b[1];
    result[1] = a[2] * b[0] - a[0] * b[2];
    result[2] = a[0] * b[1] - a[1] * b[0];
}

void vec3_normalize(Vec3 v) {
    float len = sqrtf(v[0]*v[0] + v[1]*v[1] + v[2]*v[2]);
    if (len > 0.0f) {
        v[0] /= len;
        v[1] /= len;
        v[2] /= len;
    }
}

float vec3_dot(const Vec3 a, const Vec3 b) {
    return a[0]*b[0] + a[1]*b[1] + a[2]*b[2];
}

void vec3_subtract(Vec3 result, const Vec3 a, const Vec3 b) {
    result[0] = a[0] - b[0];
    result[1] = a[1] - b[1];
    result[2] = a[2] - b[2];
}