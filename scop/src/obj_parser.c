#include "obj_parser.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LINE 256

void calculate_mesh_center(Mesh* mesh) {
    Vec3 min = {mesh->vertices[0][0], mesh->vertices[0][1], mesh->vertices[0][2]};
    Vec3 max = {mesh->vertices[0][0], mesh->vertices[0][1], mesh->vertices[0][2]};
    
    for (int i = 1; i < mesh->vertex_count; i++) {
        for (int j = 0; j < 3; j++) {
            if (mesh->vertices[i][j] < min[j]) min[j] = mesh->vertices[i][j];
            if (mesh->vertices[i][j] > max[j]) max[j] = mesh->vertices[i][j];
        }
    }
    
    mesh->center[0] = (min[0] + max[0]) * 0.5f;
    mesh->center[1] = (min[1] + max[1]) * 0.5f;
    mesh->center[2] = (min[2] + max[2]) * 0.5f;
    
    float max_extent = 0.0f;
    for (int j = 0; j < 3; j++) {
        float extent = max[j] - min[j];
        if (extent > max_extent) max_extent = extent;
    }
    mesh->scale = 2.0f / max_extent;
}

Mesh* load_obj(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error: Cannot open file %s\n", filename);
        return NULL;
    }
    
    Mesh* mesh = calloc(1, sizeof(Mesh));
    Vec3* temp_v = malloc(10000 * sizeof(Vec3));
    unsigned int* temp_i = malloc(30000 * sizeof(unsigned int));
    int v_count = 0, i_count = 0;
    
    char line[MAX_LINE];
    int face_line_count = 0;
    
    while (fgets(line, MAX_LINE, file)) {
        
        // Skip comments, empty lines
        if (line[0] == '#' || line[0] == '\n' || line[0] == '\r') {
            continue;
        }
        
        // Skip material/group lines
        if (line[0] == 'g' || line[0] == 's' || line[0] == 'o' ||
            strncmp(line, "mtllib", 6) == 0 || strncmp(line, "usemtl", 6) == 0) {
            continue;
        }
        
        if (line[0] == 'v' && (line[1] == ' ' || line[1] == '\t')) {
            // Parse vertex
            if (v_count >= 10000) {
                fprintf(stderr, "Too many vertices!\n");
                continue;
            }
            int parsed = sscanf(line + 2, "%f %f %f", 
                &temp_v[v_count][0], 
                &temp_v[v_count][1], 
                &temp_v[v_count][2]);
            if (parsed == 3) {
                v_count++;
            }
        }
        else if (line[0] == 'f' && (line[1] == ' ' || line[1] == '\t')) {
            face_line_count++;
            
            // Parse face - handle multiple formats
            unsigned int v[4] = {0}, vt[4] = {0}, vn[4] = {0};
            int n = 0;
            
            // Skip 'f' and any whitespace
            char* ptr = line + 1;
            while (*ptr == ' ' || *ptr == '\t') ptr++;
            
            // Debug first face
            if (face_line_count == 1) {
                printf("DEBUG: First face line: '%s'\n", line);
                printf("DEBUG: Parsing from: '%s'\n", ptr);
            }
            
            // Try simple v format FIRST (most common)
            int result = sscanf(ptr, "%u %u %u %u", &v[0], &v[1], &v[2], &v[3]);
            if (face_line_count == 1) printf("DEBUG: Simple scan returned %d, v=[%u %u %u %u]\n", result, v[0], v[1], v[2], v[3]);
            if (result >= 3) {
                n = result;
            }
            
            // Try v/vt/vn format
            if (n == 0) {
                result = sscanf(ptr, "%u/%u/%u %u/%u/%u %u/%u/%u %u/%u/%u",
                    &v[0], &vt[0], &vn[0], &v[1], &vt[1], &vn[1],
                    &v[2], &vt[2], &vn[2], &v[3], &vt[3], &vn[3]);
                if (result >= 9) {
                    n = result / 3;
                }
            }
            
            // Try v//vn format
            if (n == 0) {
                result = sscanf(ptr, "%u//%u %u//%u %u//%u %u//%u",
                    &v[0], &vn[0], &v[1], &vn[1], &v[2], &vn[2], &v[3], &vn[3]);
                if (result >= 6) {
                    n = result / 2;
                }
            }
            
            // Try v/vt format
            if (n == 0) {
                result = sscanf(ptr, "%u/%u %u/%u %u/%u %u/%u",
                    &v[0], &vt[0], &v[1], &vt[1], &v[2], &vt[2], &v[3], &vt[3]);
                if (result >= 6) {
                    n = result / 2;
                }
            }
            
            if (face_line_count == 1) printf("DEBUG: Final n=%d\n", n);
            
            // Add triangles (cast to unsigned for comparison)
            if (n >= 3) {
                // Check if indices are valid
                if (v[0] > 0 && v[0] <= (unsigned int)v_count && 
                    v[1] > 0 && v[1] <= (unsigned int)v_count && 
                    v[2] > 0 && v[2] <= (unsigned int)v_count) {
                    
                    if (i_count + 3 < 30000) {
                        temp_i[i_count++] = v[0] - 1;
                        temp_i[i_count++] = v[1] - 1;
                        temp_i[i_count++] = v[2] - 1;
                    }
                    
                    // Quad to triangles
                    if (n == 4 && v[3] > 0 && v[3] <= (unsigned int)v_count && i_count + 3 < 30000) {
                        temp_i[i_count++] = v[0] - 1;
                        temp_i[i_count++] = v[2] - 1;
                        temp_i[i_count++] = v[3] - 1;
                    }
                    
                    if (face_line_count == 1) printf("DEBUG: Added triangle!\n");
                } else {
                    if (face_line_count == 1) {
                        printf("DEBUG: Invalid indices! v[0]=%u v[1]=%u v[2]=%u (v_count=%d)\n", 
                               v[0], v[1], v[2], v_count);
                    }
                }
            } else {
                if (face_line_count == 1) printf("DEBUG: n < 3, failed to parse\n");
            }
        }
    }
    fclose(file);
    
    printf("Face lines found: %d\n", face_line_count);
    printf("Parsed: %d vertices, %d indices\n", v_count, i_count);
    
    if (v_count == 0 || i_count == 0) {
        fprintf(stderr, "Error: No valid geometry found in OBJ file\n");
        free(temp_v);
        free(temp_i);
        free(mesh);
        return NULL;
    }
    
    mesh->vertex_count = v_count;
    mesh->index_count = i_count;
    mesh->vertices = malloc(v_count * sizeof(Vec3));
    mesh->indices = malloc(i_count * sizeof(unsigned int));
    mesh->colors = malloc(v_count * 3 * sizeof(float));
    mesh->tex_coords = malloc(v_count * 2 * sizeof(float));
    
    memcpy(mesh->vertices, temp_v, v_count * sizeof(Vec3));
    memcpy(mesh->indices, temp_i, i_count * sizeof(unsigned int));
    free(temp_v);
    free(temp_i);
    
    // Calculate center
    Vec3 min = {mesh->vertices[0][0], mesh->vertices[0][1], mesh->vertices[0][2]};
    Vec3 max = {min[0], min[1], min[2]};
    for (int i = 0; i < v_count; i++) {
        for (int j = 0; j < 3; j++) {
            if (mesh->vertices[i][j] < min[j]) min[j] = mesh->vertices[i][j];
            if (mesh->vertices[i][j] > max[j]) max[j] = mesh->vertices[i][j];
        }
    }
    mesh->center[0] = (min[0] + max[0]) * 0.5f;
    mesh->center[1] = (min[1] + max[1]) * 0.5f;
    mesh->center[2] = (min[2] + max[2]) * 0.5f;
    
    float max_extent = 0.0f;
    for (int j = 0; j < 3; j++) {
        float extent = max[j] - min[j];
        if (extent > max_extent) max_extent = extent;
    }
    mesh->scale = 2.0f / max_extent;
    
    calculate_mesh_center(mesh);
    
    // Generate smooth gray colors for better shading
    for (int i = 0; i < mesh->index_count; i += 3) {
        Vec3 v0, v1, v2, e1, e2, n;
        memcpy(v0, mesh->vertices[mesh->indices[i]], sizeof(Vec3));
        memcpy(v1, mesh->vertices[mesh->indices[i+1]], sizeof(Vec3));
        memcpy(v2, mesh->vertices[mesh->indices[i+2]], sizeof(Vec3));
        
        vec3_subtract(e1, v1, v0);
        vec3_subtract(e2, v2, v0);
        vec3_cross(n, e1, e2);
        vec3_normalize(n);
        
        // Smooth grayscale based on normal direction
        // This creates the nice faceted look like in your images
        float gray = 0.6f + (n[0] * 0.15f + n[1] * 0.2f + n[2] * 0.15f);
        gray = fminf(fmaxf(gray, 0.5f), 0.9f);
        
        for (int j = 0; j < 3; j++) {
            int idx = mesh->indices[i + j];
            mesh->colors[idx * 3] = gray;
            mesh->colors[idx * 3 + 1] = gray;
            mesh->colors[idx * 3 + 2] = gray;
        }
    }
    
    // Better UV mapping - spherical projection to avoid stretching
    for (int i = 0; i < v_count; i++) {
        // Normalize vertex position relative to center
        float x = mesh->vertices[i][0] - mesh->center[0];
        float y = mesh->vertices[i][1] - mesh->center[1];
        float z = mesh->vertices[i][2] - mesh->center[2];
        
        // Calculate spherical coordinates
        float len = sqrtf(x*x + y*y + z*z);
        if (len > 0.0001f) {
            x /= len;
            y /= len;
            z /= len;
        }
        
        // Convert to UV coordinates (spherical mapping)
        float u = 0.5f + atan2f(z, x) / (2.0f * M_PI);
        float v = 0.5f - asinf(y) / M_PI;
        
        mesh->tex_coords[i * 2] = u;
        mesh->tex_coords[i * 2 + 1] = v;
    }
    
    printf("Loaded: %d vertices, %d triangles\n", v_count, i_count / 3);
    return mesh;
}

void free_mesh(Mesh* mesh) {
    if (mesh) {
        free(mesh->vertices);
        free(mesh->tex_coords);
        free(mesh->indices);
        free(mesh->colors);
        free(mesh);
    }
}