#ifndef CAMERA_H
#define CAMERA_H

#include <GLFW/glfw3.h>
#include "shared.h"

// Update camera direction vectors based on yaw and pitch
void UpdateCameraVectors(camera* Cam);

// Process keyboard input for camera movement
void ProcessKeyboard(camera* Cam, GLFWwindow* Window, float DeltaTime, int IsMenuOpen);

// Handle mouse movement for camera rotation
void MouseCallback(GLFWwindow* Window, double XPos, double YPos);

#endif