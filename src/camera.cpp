#include "camera.h"

void UpdateCameraVectors(camera* Cam)
{
    glm::vec3 Front;
    Front.x = cosf(glm::radians(Cam->Yaw)) * cosf(glm::radians(Cam->Pitch));
    Front.y = sinf(glm::radians(Cam->Pitch));
    Front.z = sinf(glm::radians(Cam->Yaw)) * cosf(glm::radians(Cam->Pitch));
    Cam->Front = glm::normalize(Front);
    Cam->Right = glm::normalize(glm::cross(Cam->Front, glm::vec3(0.0f, 1.0f, 0.0f)));
    Cam->Up = glm::normalize(glm::cross(Cam->Right, Cam->Front));
}

void ProcessKeyboard(camera* Cam, GLFWwindow* Window, float DeltaTime, int IsMenuOpen)
{
    // Handle F11 for fullscreen toggle with latching
    static bool F11Pressed = false;
    if (glfwGetKey(Window, GLFW_KEY_F11) == GLFW_PRESS)
    {
        if (!F11Pressed)
        {
            ToggleFullscreen(Window);
            F11Pressed = true;
        }
    }
    else
    {
        F11Pressed = false;
    }

    // Don't process movement if menu is open or camera is locked
    if (IsMenuOpen) return;
    if (Cam->Locked) return;

    // Calculate movement velocity based on delta time
    float Velocity = Cam->MovementSpeed * DeltaTime;
    
    // WASD for horizontal movement, Space/Ctrl for vertical
    if (glfwGetKey(Window, GLFW_KEY_W) == GLFW_PRESS)
        Cam->Position += Cam->Front * Velocity;
    if (glfwGetKey(Window, GLFW_KEY_S) == GLFW_PRESS)
        Cam->Position -= Cam->Front * Velocity;
    if (glfwGetKey(Window, GLFW_KEY_A) == GLFW_PRESS)
        Cam->Position -= Cam->Right * Velocity;
    if (glfwGetKey(Window, GLFW_KEY_D) == GLFW_PRESS)
        Cam->Position += Cam->Right * Velocity;
    if (glfwGetKey(Window, GLFW_KEY_SPACE) == GLFW_PRESS)
        Cam->Position.y += Velocity;
    if (glfwGetKey(Window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS)
        Cam->Position.y -= Velocity;
}

void MouseCallback(GLFWwindow* Window, double XPos, double YPos)
{
    // Reset first mouse flag when cursor is visible (menu open)
    if (glfwGetInputMode(Window, GLFW_CURSOR) == GLFW_CURSOR_NORMAL)
    {
        camera* Cam = (camera*)glfwGetWindowUserPointer(Window);
        Cam->FirstMouse = 1; 
        return;
    }

    camera* Cam = (camera*)glfwGetWindowUserPointer(Window);
    if (Cam->Locked) return;  // Don't rotate if camera is locked
    
    // Initialize mouse position on first movement
    if (Cam->FirstMouse)
    {
        Cam->LastX = (float)XPos;
        Cam->LastY = (float)YPos;
        Cam->FirstMouse = 0;
    }
    
    // Calculate mouse offset and update yaw/pitch
    float XOffset = (float)XPos - Cam->LastX;
    float YOffset = Cam->LastY - (float)YPos;
    Cam->LastX = (float)XPos;
    Cam->LastY = (float)YPos;
    
    XOffset *= Cam->MouseSensitivity;
    YOffset *= Cam->MouseSensitivity;
    
    Cam->Yaw += XOffset;
    Cam->Pitch += YOffset;
    
    // Clamp pitch to prevent camera flip
    if (Cam->Pitch > 89.0f)
        Cam->Pitch = 89.0f;
    if (Cam->Pitch < -89.0f)
        Cam->Pitch = -89.0f;
    
    UpdateCameraVectors(Cam);
}
