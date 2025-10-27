#include "renderer.h"
#include "scop.h"
#include "shader.h"
#include "texture.h"
#include "matrix.h"

RenderContext* init_renderer(Mesh* mesh) {
    RenderContext* ctx = calloc(1, sizeof(RenderContext));
    
    ctx->shader_program = create_shader_program("/Users/Inaara/42/scop/shaders/vertex.glsl", "/Users/Inaara/42/scop/shaders/fragment.glsl");
    if (!ctx->shader_program) {
        free(ctx);
        return NULL;
    }
    
    const char* tex_files[] = {"/Users/Inaara/42/scop/resources/trex.bmp", "/Users/Inaara/42/scop/resources/texture2.bmp", 
                                "/Users/Inaara/42/scop/resources/texture3.bmp", "/Users/Inaara/42/scop/resources/texture4.bmp"};
    
    for (int i = 0; i < 4; i++) {
        ctx->textures[i] = load_bmp_texture(tex_files[i]);
        if (ctx->textures[i] > 0) ctx->num_textures++;
    }
    
    g_app.num_textures = ctx->num_textures;
    
    glGenVertexArrays(1, &ctx->VAO);
    glBindVertexArray(ctx->VAO);
    
    glGenBuffers(1, &ctx->VBO_vertices);
    glBindBuffer(GL_ARRAY_BUFFER, ctx->VBO_vertices);
    glBufferData(GL_ARRAY_BUFFER, mesh->vertex_count * sizeof(Vec3), mesh->vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(0);
    
    glGenBuffers(1, &ctx->VBO_colors);
    glBindBuffer(GL_ARRAY_BUFFER, ctx->VBO_colors);
    glBufferData(GL_ARRAY_BUFFER, mesh->vertex_count * 3 * sizeof(float), mesh->colors, GL_STATIC_DRAW);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(1);
    
    glGenBuffers(1, &ctx->VBO_texcoords);
    glBindBuffer(GL_ARRAY_BUFFER, ctx->VBO_texcoords);
    glBufferData(GL_ARRAY_BUFFER, mesh->vertex_count * 2 * sizeof(float), mesh->tex_coords, GL_STATIC_DRAW);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(2);
    
    glGenBuffers(1, &ctx->EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ctx->EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, mesh->index_count * sizeof(unsigned int), mesh->indices, GL_STATIC_DRAW);
    
    glBindVertexArray(0);
    return ctx;
}

void render_frame(RenderContext* ctx, Mesh* mesh) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glUseProgram(ctx->shader_program);
    
    // Create separate transformation matrices
    Mat4 translation, rotation, scale, temp, model;
    Mat4 view, projection, mvp;
    
    // 1. Translation matrix (world position)
    mat4_identity(translation);
    translation[12] = g_app.position[0];
    translation[13] = g_app.position[1];
    translation[14] = g_app.position[2];
    
    // 2. Rotation matrix (around Y axis)
    mat4_identity(rotation);
    float c = cosf(g_app.rotation_angle);
    float s = sinf(g_app.rotation_angle);
    rotation[0] = c;
    rotation[2] = -s;
    rotation[8] = s;
    rotation[10] = c;
    
    // 3. Scale matrix
    mat4_identity(scale);
    scale[0] = mesh->scale;
    scale[5] = mesh->scale;
    scale[10] = mesh->scale;
    
    // 4. Centering matrix (move center to origin)
    Mat4 center;
    mat4_identity(center);
    center[12] = -mesh->center[0];
    center[13] = -mesh->center[1];
    center[14] = -mesh->center[2];
    
    // Build model matrix: Translation * Rotation * Scale * Center
    // This order ensures rotation happens in local space!
    mat4_identity(model);
    mat4_multiply(temp, scale, center);        // Scale * Center
    mat4_multiply(model, rotation, temp);      // Rotation * (Scale * Center)
    mat4_multiply(temp, translation, model);   // Translation * (Rotation * Scale * Center)
    memcpy(model, temp, sizeof(Mat4));
    
    // View matrix (camera)
    Vec3 eye = {0.0f, 0.0f, 5.0f};
    Vec3 center_view = {0.0f, 0.0f, 0.0f};
    Vec3 up = {0.0f, 1.0f, 0.0f};
    mat4_look_at(view, eye, center_view, up);
    
    // Projection matrix (perspective)
    float aspect = (float)WINDOW_WIDTH / (float)WINDOW_HEIGHT;
    mat4_perspective(projection, 45.0f * M_PI / 180.0f, aspect, 0.1f, 100.0f);
    
    // Combine: MVP = Projection * View * Model
    mat4_identity(mvp);
    mat4_multiply(mvp, view, model);
    mat4_multiply(temp, projection, mvp);
    memcpy(mvp, temp, sizeof(Mat4));
    
    glUniformMatrix4fv(glGetUniformLocation(ctx->shader_program, "u_MVP"), 1, GL_FALSE, mvp);
    glUniform1f(glGetUniformLocation(ctx->shader_program, "u_TextureBlend"), g_app.texture_blend);
    glUniform1i(glGetUniformLocation(ctx->shader_program, "u_Texture"), 0);
    
    glActiveTexture(GL_TEXTURE0);
    if (ctx->num_textures > 0) {
        glBindTexture(GL_TEXTURE_2D, ctx->textures[g_app.current_texture]);
    }
    
    glBindVertexArray(ctx->VAO);
    glDrawElements(GL_TRIANGLES, mesh->index_count, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

void cleanup_renderer(RenderContext* ctx) {
    if (ctx) {
        glDeleteVertexArrays(1, &ctx->VAO);
        glDeleteBuffers(1, &ctx->VBO_vertices);
        glDeleteBuffers(1, &ctx->VBO_colors);
        glDeleteBuffers(1, &ctx->VBO_texcoords);
        glDeleteBuffers(1, &ctx->EBO);
        glDeleteProgram(ctx->shader_program);
        for (int i = 0; i < 4; i++) {
            if (ctx->textures[i]) glDeleteTextures(1, &ctx->textures[i]);
        }
        free(ctx);
    }
}