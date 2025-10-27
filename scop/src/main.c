#include "scop.h"
#include "obj_parser.h"
#include "renderer.h"
#include "controls.h"

AppState g_app = {0};

static void error_callback(int error, const char* description) {
    fprintf(stderr, "GLFW Error %d: %s\n", error, description);
}

int main(int argc, char** argv) {
    const char* obj_file = "/Users/Inaara/42/scop/resources/teapot.obj";
    if (argc > 1) obj_file = argv[1];
    
    printf("SCOP - 3D Viewer\nLoading: %s\n\n", obj_file);
    
    glfwSetErrorCallback(error_callback);
    if (!glfwInit()) {
        fprintf(stderr, "Failed to initialize GLFW\n");
        return 1;
    }
    
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    #ifdef __APPLE__
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    #endif
    
    g_app.window = glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT, WINDOW_TITLE, NULL, NULL);
    if (!g_app.window) {
        fprintf(stderr, "Failed to create GLFW window\n");
        glfwTerminate();
        return 1;
    }
    
    glfwMakeContextCurrent(g_app.window);
    glfwSwapInterval(1);
    
    g_app.rotation_angle = 0.0f;
    g_app.position[0] = g_app.position[1] = g_app.position[2] = 0.0f;
    g_app.texture_blend = 0.0f;
    g_app.texture_enabled = 0;
    g_app.transition_speed = 2.0f;
    g_app.current_texture = 0;
    g_app.num_textures = 0;
    
    setup_callbacks(g_app.window);
    
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
    
    Mesh* mesh = load_obj(obj_file);
    if (!mesh) {
        fprintf(stderr, "Failed to load OBJ file\n");
        glfwDestroyWindow(g_app.window);
        glfwTerminate();
        return 1;
    }
    
    RenderContext* renderer = init_renderer(mesh);
    if (!renderer) {
        fprintf(stderr, "Failed to initialize renderer\n");
        free_mesh(mesh);
        glfwDestroyWindow(g_app.window);
        glfwTerminate();
        return 1;
    }
    
    printf("\nControls:\n");
    printf("  Arrow Keys - Move X/Y\n");
    printf("  W/S        - Move Z\n");
    printf("  T          - Toggle texture\n");
    printf("  1/2/3/4    - Switch texture\n");
    printf("  B          - Change background\n");
    printf("  R          - Reset\n");
    printf("  ESC        - Exit\n\n");
    
    double last_time = glfwGetTime();
    while (!glfwWindowShouldClose(g_app.window)) {
        double current_time = glfwGetTime();
        float delta_time = (float)(current_time - last_time);
        last_time = current_time;
        
        update_state(delta_time);
        render_frame(renderer, mesh);
        
        glfwSwapBuffers(g_app.window);
        glfwPollEvents();
    }
    
    cleanup_renderer(renderer);
    free_mesh(mesh);
    glfwDestroyWindow(g_app.window);
    glfwTerminate();
    
    return 0;
}