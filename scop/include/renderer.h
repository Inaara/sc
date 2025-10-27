#ifndef RENDERER_H
#define RENDERER_H

#include "obj_parser.h"

typedef struct {
    unsigned int VAO;
    unsigned int VBO_vertices;
    unsigned int VBO_colors;
    unsigned int VBO_texcoords;
    unsigned int EBO;
    unsigned int shader_program;
    unsigned int textures[4];
    int num_textures;
} RenderContext;

RenderContext* init_renderer(Mesh* mesh);
void render_frame(RenderContext* ctx, Mesh* mesh);
void cleanup_renderer(RenderContext* ctx);

#endif