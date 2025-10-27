#ifndef OBJ_PARSER_H
#define OBJ_PARSER_H

#include "matrix.h"

typedef struct {
    Vec3* vertices;
    float* tex_coords;
    unsigned int* indices;
    float* colors;
    int vertex_count;
    int texcoord_count;
    int index_count;
    Vec3 center;
    float scale;
} Mesh;

Mesh* load_obj(const char* filename);
void calculate_mesh_center(Mesh* mesh);
void free_mesh(Mesh* mesh);

#endif