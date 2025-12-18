#ifndef COMMON_H
#define COMMON_H

#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

enum scene_type
{
    SCENE_3D_ORBITAL_GRAVITY,      // 3D scene with orbiting bodies and grid distortion
    SCENE_2D_SPACETIME_CURVATURE   // 2D scene showing spacetime warping
};

struct camera
{
    glm::vec3 Position;      // Camera position in world space
    glm::vec3 Front;         // Direction camera is facing
    glm::vec3 Up;            // Up direction for camera
    glm::vec3 Right;         // Right direction for camera
    float Yaw;               // Horizontal rotation angle
    float Pitch;             // Vertical rotation angle
    float MovementSpeed;     // Speed of camera movement
    float MouseSensitivity;  // Mouse look sensitivity
    int FirstMouse;          // Flag for first mouse movement
    float LastX;             // Last mouse X position
    float LastY;             // Last mouse Y position
    int Locked;              // Whether camera is locked (auto-rotate mode)
};

// Mesh data for 3D geometry
struct mesh
{
    glm::vec3* Vertices;           // Array of vertex positions
    glm::vec3* OriginalPositions;  // Original positions (for grid distortion)
    glm::vec3* Normals;            // Array of vertex normals
    unsigned int* Indices;         // Array of triangle indices
    int VertexCount;               // Number of vertices
    int NormalCount;               // Number of normals
    int IndexCount;                // Number of indices
    unsigned int Vao;              // Vertex Array Object ID
    unsigned int Vbo;              // Vertex Buffer Object ID
    unsigned int Nbo;              // Normal Buffer Object ID
    unsigned int Ebo;              // Element Buffer Object ID
};

// Toggle between fullscreen and windowed mode
void ToggleFullscreen(GLFWwindow* Window);

// Calculate linear index from 3D grid coordinates
static inline unsigned int GetGridIndex(int X, int Y, int Z, int Divisions)
{
    int Dim = Divisions + 1;
    return (unsigned int)(Z * Dim * Dim + Y * Dim + X);
}

#endif