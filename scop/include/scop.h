#ifndef SCOP_H
#define SCOP_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define GLFW_INCLUDE_NONE

#ifdef __APPLE__
    #define GL_SILENCE_DEPRECATION
    #define GL_DO_NOT_WARN_IF_MULTI_GL_VERSION_HEADERS_INCLUDED
    #include <OpenGL/gl3.h>
#else
    #include <GL/gl.h>
#endif

#include <GLFW/glfw3.h>

#define WINDOW_WIDTH 1024
#define WINDOW_HEIGHT 768
#define WINDOW_TITLE "SCOP - 3D Viewer"

typedef struct {
    GLFWwindow* window;
    float rotation_angle;
    float position[3];
    float texture_blend;
    int texture_enabled;
    float transition_speed;
    int current_texture;
    int num_textures;
} AppState;

extern AppState g_app;

#endif