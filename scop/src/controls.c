#include "controls.h"
#include "scop.h"

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    (void)scancode;
    (void)mods;
    
    if (action == GLFW_PRESS) {
        if (key == GLFW_KEY_ESCAPE) {
            glfwSetWindowShouldClose(window, GLFW_TRUE);
        }
        else if (key == GLFW_KEY_T) {
            g_app.texture_enabled = !g_app.texture_enabled;
            printf("Texture %s\n", g_app.texture_enabled ? "ON" : "OFF");
        }
        else if (key >= GLFW_KEY_1 && key <= GLFW_KEY_4) {
            int tex = key - GLFW_KEY_1;
            if (tex < g_app.num_textures) {
                g_app.current_texture = tex;
                printf("Texture %d\n", tex + 1);
            }
        }
        else if (key == GLFW_KEY_B) {
            // Cycle background colors
            static int bg_mode = 0;
            bg_mode = (bg_mode + 1) % 3;
            if (bg_mode == 0) {
                glClearColor(0.1f, 0.1f, 0.15f, 1.0f); // Dark blue
                printf("Background: Dark\n");
            } else if (bg_mode == 1) {
                glClearColor(0.3f, 0.3f, 0.25f, 1.0f); // Light olive
                printf("Background: Light\n");
            } else {
                glClearColor(0.0f, 0.0f, 0.0f, 1.0f); // Black
                printf("Background: Black\n");
            }
        }
        else if (key == GLFW_KEY_R) {
            g_app.position[0] = g_app.position[1] = g_app.position[2] = 0.0f;
            g_app.rotation_angle = 0.0f;
            printf("Reset\n");
        }
    }
}

void update_state(float dt) {
    float speed = 2.0f * dt;
    
    if (glfwGetKey(g_app.window, GLFW_KEY_LEFT) == GLFW_PRESS)
        g_app.position[0] -= speed;
    if (glfwGetKey(g_app.window, GLFW_KEY_RIGHT) == GLFW_PRESS)
        g_app.position[0] += speed;
    if (glfwGetKey(g_app.window, GLFW_KEY_UP) == GLFW_PRESS)
        g_app.position[1] += speed;
    if (glfwGetKey(g_app.window, GLFW_KEY_DOWN) == GLFW_PRESS)
        g_app.position[1] -= speed;
    if (glfwGetKey(g_app.window, GLFW_KEY_W) == GLFW_PRESS)
        g_app.position[2] += speed;
    if (glfwGetKey(g_app.window, GLFW_KEY_S) == GLFW_PRESS)
        g_app.position[2] -= speed;
    
    g_app.rotation_angle += 0.5f * dt;
    if (g_app.rotation_angle > 2.0f * M_PI)
        g_app.rotation_angle -= 2.0f * M_PI;
    
    if (g_app.texture_enabled) {
        g_app.texture_blend += g_app.transition_speed * dt;
        if (g_app.texture_blend > 1.0f) g_app.texture_blend = 1.0f;
    } else {
        g_app.texture_blend -= g_app.transition_speed * dt;
        if (g_app.texture_blend < 0.0f) g_app.texture_blend = 0.0f;
    }
}

void setup_callbacks(GLFWwindow* window) {
    glfwSetKeyCallback(window, key_callback);
}