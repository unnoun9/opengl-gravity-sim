#include "shared.h"

extern bool IsFullscreen;
extern int WindowedX, WindowedY, WindowedW, WindowedH;

void ToggleFullscreen(GLFWwindow* Window)
{
    IsFullscreen = !IsFullscreen;
    
    if (IsFullscreen)
    {
        glfwGetWindowPos(Window, &WindowedX, &WindowedY);
        glfwGetWindowSize(Window, &WindowedW, &WindowedH);
        
        GLFWmonitor* Monitor = glfwGetPrimaryMonitor();
        const GLFWvidmode* Mode = glfwGetVideoMode(Monitor);
        
        glfwSetWindowMonitor(Window, Monitor, 0, 0, Mode->width, Mode->height, Mode->refreshRate);
    }
    else
    {
        glfwSetWindowMonitor(Window, NULL, WindowedX, WindowedY, WindowedW, WindowedH, 0);
    }
}