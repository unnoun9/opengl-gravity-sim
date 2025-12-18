#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "shared.h"
#include "shader.h"
#include "camera.h"
#include "mesh.h"

// Global state
bool IsFullscreen = true;
int WindowedX, WindowedY, WindowedW, WindowedH;

// Handle window resize events
void FramebufferSizeCallback(GLFWwindow* Window, int Width, int Height)
{
    glViewport(0, 0, Width, Height);
}

int main(void)
{
    //
    // Initialize everything (contains a lot of boilerplate code)
    //

    // Initialize GLFW
    if (!glfwInit())
    {
        printf("Failed to initialize GLFW\n");
        return -1;
    }
    
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_SAMPLES, 4);
    
    // Create window (start in fullscreen)
    GLFWmonitor* Monitor = glfwGetPrimaryMonitor();
    const GLFWvidmode* Mode = glfwGetVideoMode(Monitor);
    WindowedW = 1360; // Store windowed mode defaults for when user exits fullscreen
    WindowedH = 860;
    WindowedX = (Mode->width - WindowedW) / 2;
    WindowedY = (Mode->height - WindowedH) / 2;
    GLFWwindow* Window = glfwCreateWindow(Mode->width, Mode->height, "World's best gravity simlator", Monitor, NULL);
    if (!Window)
    {
        printf("Failed to create GLFW window\n");
        glfwTerminate();
        return -1;
    }
    
    glfwMakeContextCurrent(Window);
    glfwSwapInterval(1);
    
    glfwSetFramebufferSizeCallback(Window, FramebufferSizeCallback);
    
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        printf("Failed to initialize GLAD\n");
        return -1;
    }
    
    // Setup camera
    camera Cam = {};
    Cam.Position = glm::vec3(0.0f, 5.0f, 30.0f);
    Cam.Front = glm::vec3(0.0f, 0.0f, -1.0f);
    Cam.Up = glm::vec3(0.0f, 1.0f, 0.0f);
    Cam.Yaw = -90.0f;
    Cam.Pitch = -5.0f;
    Cam.MovementSpeed = 10.0f;
    Cam.MouseSensitivity = 0.03f;
    Cam.FirstMouse = 1;
    Cam.LastX = 640.0f;
    Cam.LastY = 360.0f;
    Cam.Locked = 0;
    UpdateCameraVectors(&Cam);
    
    // Setup callbacks
    glfwSetWindowUserPointer(Window, &Cam);
    glfwSetCursorPosCallback(Window, MouseCallback);
    
    // Menu starts open by default
    int IsMenuOpen = 1; 
    glfwSetInputMode(Window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
    
    scene_type CurrentScene = SCENE_3D_ORBITAL_GRAVITY;

    // Initialize ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO* IO = &ImGui::GetIO();
    IO->ConfigFlags |= ImGuiConfigFlags_DockingEnable; 

    // Customize ImGui style
    ImGuiStyle& Style = ImGui::GetStyle();
    ImVec4* Colors = Style.Colors;
    ImFont* Font = IO->Fonts->AddFontFromFileTTF("jetbrains_mono.ttf", 18.0f);
    if (!Font)
    {
        // Fall back to default font with larger size
        ImFontConfig FontConfig;
        FontConfig.SizePixels = 18.0f;
        IO->Fonts->AddFontDefault(&FontConfig);
    }
    
    // Widget sizing
    Style.WindowPadding = ImVec2(12.0f, 12.0f);
    Style.FramePadding = ImVec2(8.0f, 4.0f);
    Style.ItemSpacing = ImVec2(10.0f, 6.0f);
    Style.ItemInnerSpacing = ImVec2(6.0f, 4.0f);
    Style.IndentSpacing = 20.0f;
    Style.ScrollbarSize = 14.0f;
    Style.GrabMinSize = 12.0f;
    
    // Rounding
    Style.WindowRounding = 8.0f;
    Style.FrameRounding = 4.0f;
    Style.PopupRounding = 4.0f;
    Style.ScrollbarRounding = 4.0f;
    Style.GrabRounding = 3.0f;
    Style.TabRounding = 4.0f;
    
    // Borders
    Style.WindowBorderSize = 1.0f;
    Style.FrameBorderSize = 0.0f;
    Style.TabBorderSize = 0.0f;
    
    // Colors
    Colors[ImGuiCol_Text] = ImVec4(0.92f, 0.92f, 0.94f, 1.00f);
    Colors[ImGuiCol_TextDisabled] = ImVec4(0.50f, 0.50f, 0.55f, 1.00f);
    Colors[ImGuiCol_WindowBg] = ImVec4(0.08f, 0.09f, 0.11f, 0.96f);
    Colors[ImGuiCol_PopupBg] = ImVec4(0.10f, 0.11f, 0.13f, 0.98f);
    Colors[ImGuiCol_Border] = ImVec4(0.25f, 0.27f, 0.32f, 0.60f);
    Colors[ImGuiCol_FrameBg] = ImVec4(0.18f, 0.19f, 0.22f, 1.00f);
    Colors[ImGuiCol_FrameBgHovered] = ImVec4(0.24f, 0.26f, 0.30f, 1.00f);
    Colors[ImGuiCol_FrameBgActive] = ImVec4(0.30f, 0.32f, 0.38f, 1.00f);
    Colors[ImGuiCol_TitleBg] = ImVec4(0.06f, 0.06f, 0.08f, 1.00f);
    Colors[ImGuiCol_TitleBgActive] = ImVec4(0.10f, 0.10f, 0.13f, 1.00f);
    Colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.06f, 0.06f, 0.08f, 0.75f);
    Colors[ImGuiCol_CheckMark] = ImVec4(0.55f, 0.75f, 0.95f, 1.00f);
    Colors[ImGuiCol_SliderGrab] = ImVec4(0.45f, 0.55f, 0.75f, 1.00f);
    Colors[ImGuiCol_SliderGrabActive] = ImVec4(0.55f, 0.70f, 0.90f, 1.00f);
    Colors[ImGuiCol_Button] = ImVec4(0.22f, 0.24f, 0.28f, 1.00f);
    Colors[ImGuiCol_ButtonHovered] = ImVec4(0.32f, 0.36f, 0.42f, 1.00f);
    Colors[ImGuiCol_ButtonActive] = ImVec4(0.40f, 0.45f, 0.52f, 1.00f);
    Colors[ImGuiCol_Header] = ImVec4(0.22f, 0.24f, 0.29f, 1.00f);
    Colors[ImGuiCol_HeaderHovered] = ImVec4(0.30f, 0.34f, 0.40f, 1.00f);
    Colors[ImGuiCol_HeaderActive] = ImVec4(0.36f, 0.40f, 0.48f, 1.00f);
    Colors[ImGuiCol_Separator] = ImVec4(0.28f, 0.30f, 0.35f, 0.80f);
    Colors[ImGuiCol_SeparatorHovered] = ImVec4(0.40f, 0.44f, 0.52f, 1.00f);
    Colors[ImGuiCol_SeparatorActive] = ImVec4(0.50f, 0.55f, 0.65f, 1.00f);
    Colors[ImGuiCol_Tab] = ImVec4(0.14f, 0.15f, 0.18f, 1.00f);
    Colors[ImGuiCol_TabHovered] = ImVec4(0.28f, 0.30f, 0.36f, 1.00f);
    Colors[ImGuiCol_TabActive] = ImVec4(0.22f, 0.24f, 0.30f, 1.00f);
    Colors[ImGuiCol_TabUnfocused] = ImVec4(0.12f, 0.13f, 0.16f, 1.00f);
    Colors[ImGuiCol_TabUnfocusedActive] = ImVec4(0.18f, 0.19f, 0.24f, 1.00f);
    Colors[ImGuiCol_ScrollbarBg] = ImVec4(0.10f, 0.11f, 0.13f, 0.80f);
    Colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.30f, 0.32f, 0.38f, 1.00f);
    Colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.38f, 0.40f, 0.48f, 1.00f);
    Colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.45f, 0.48f, 0.56f, 1.00f);

    
    ImGui_ImplGlfw_InitForOpenGL(Window, true);
    ImGui_ImplOpenGL3_Init("#version 330");
    
    // Enable OpenGL features
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_MULTISAMPLE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
    // Load shader files from disk
    char* LineVertexShader = ReadShaderFile("src/shaders/line_vert.glsl");
    char* LineFragmentShader = ReadShaderFile("src/shaders/linx_frag.glsl");
    char* GridVertexShader = ReadShaderFile("src/shaders/grid_vert.glsl");
    char* GridFragmentShader = ReadShaderFile("src/shaders/grid_frag.glsl");
    char* PhongVertexShader = ReadShaderFile("src/shaders/phong_vert.glsl");
    char* PhongFragmentShader = ReadShaderFile("src/shaders/phong_frag.glsl");
    
    if (!LineVertexShader || !LineFragmentShader || !GridVertexShader || 
        !GridFragmentShader || !PhongVertexShader || !PhongFragmentShader)
    {
        printf("Failed to load shader files\n");
        return -1;
    }
    
    // Create shader programs
    unsigned int LineProgram = CreateShaderProgram(LineVertexShader, LineFragmentShader);
    unsigned int GridProgram = CreateShaderProgram(GridVertexShader, GridFragmentShader);
    unsigned int PhongProgram = CreateShaderProgram(PhongVertexShader, PhongFragmentShader);
 
    // Create 3D assets
    mesh CubeGrid = {};
    CreateCubeGrid(&CubeGrid, 20.0f, 6);
    mesh Sphere1 = {};
    mesh Sphere2 = {};
    mesh Sphere3 = {};
    CreateSphere(&Sphere1, 1.0f, 20);
    CreateSphere(&Sphere2, 0.5f, 20);
    CreateSphere(&Sphere3, 0.5f, 20);
    
    // Create 2D spacetime grid assets
    mesh SpacetimeMesh = {};
    mesh SpacetimeWireframe = {};
    CreateSpacetimeGrid(&SpacetimeMesh, 20.0f, 80);
    CreateGridLines(&SpacetimeWireframe, 20.0f, 80);
    
    // Scene 1: 3D Orbital Gravity parameters
    float S1OrbitRadius1 = 6.0f;
    float S1OrbitRadius2 = 9.0f;
    float S1OrbitSpeed = 0.5f;
    float S1Mass1 = 5.0f;
    float S1Mass2 = 1.0f;
    float S1Mass3 = 1.5f;
    float S1DistortionStrength = 1.5f;
    float S1DistortionSoftening = 1.0f;
    int S1RotateCamera = 0;
    float S1CameraAngle = 0.0f;
    float S1CameraDistance = 35.0f;
    int S1ShowGrid = 1;
    float S1GridLineWidth = 1.0f;
    glm::vec3 S1GridColor = glm::vec3(0.5f, 0.5f, 0.6f);
    float S1OrbitSpeed1 = 1.0f;
    float S1OrbitSpeed2 = 0.7f;
    float S1OrbitPhase1 = 0.0f;
    float S1OrbitPhase2 = 2.0f;
    float S1PlanetRotationSpeed = 50.0f;
    
    // Scene 2: 2D Spacetime Curvature parameters
    float S2OrbitRadius = 5.0f;
    float S2OrbitSpeed = 1.0f;
    float S2Mass1 = 2.0f;
    float S2Mass2 = 1.5f;
    int S2ShowMesh = 0;
    int S2RotateCamera = 0;
    float S2CameraAngle = 0.0f;
    float S2CameraDistance = 25.0f;
    float S2GridLineWidth = 2.0f;
    float S2WarpIntensity = 1.0f;
    glm::vec3 S2Sphere1Color = glm::vec3(1.0f, 0.65f, 0.65f);
    glm::vec3 S2Sphere2Color = glm::vec3(0.6f, 0.75f, 1.0f);
    float S2PlanetRotationSpeed = 50.0f;

    // Simulation state
    float SimulationTime = 0.0f;
    float PlanetRotationAngle = 0.0f;
    
    glm::vec3 BallPositions[3];  // Positions of celestial bodies
    float BallMasses[3];         // Masses of celestial bodies
    
    // Timing
    float LastFrameTime = (float)glfwGetTime();
    int EscapePressedLastFrame = 0;
    
    // UI animation variables
    float SmoothWindowAlpha = 0.95f;
    float SmoothOverlayAlpha = 0.7f;

    // Crosshair setting
    int ShowCrosshair = 1;
    
    //
    // Main render loop
    //

    while (!glfwWindowShouldClose(Window))
    {
        glfwPollEvents();
        
        // Handle ESC key to toggle menu (with latching to prevent rapid toggling)
        int EscapeState = glfwGetKey(Window, GLFW_KEY_ESCAPE);
        if (EscapeState == GLFW_PRESS && !EscapePressedLastFrame)
        {
            IsMenuOpen = !IsMenuOpen;
            
            if (IsMenuOpen)
                glfwSetInputMode(Window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
            else
                glfwSetInputMode(Window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
                
            Cam.FirstMouse = 1;
        }
        EscapePressedLastFrame = (EscapeState == GLFW_PRESS);
        
        // Calculate delta time for frame-rate independent movement
        float CurrentFrameTime = (float)glfwGetTime();
        float DeltaTime = CurrentFrameTime - LastFrameTime;
        LastFrameTime = CurrentFrameTime;
        
        // Update planet rotation animation
        if (CurrentScene == SCENE_3D_ORBITAL_GRAVITY)
            PlanetRotationAngle += DeltaTime * S1PlanetRotationSpeed;
        else if (CurrentScene == SCENE_2D_SPACETIME_CURVATURE)
            PlanetRotationAngle += DeltaTime * S2PlanetRotationSpeed;
        
        //
        // Update physics for current scene
        //

        if (CurrentScene == SCENE_3D_ORBITAL_GRAVITY)
        {
             // Advance simulation time
             SimulationTime += DeltaTime * S1OrbitSpeed;
             
             // Calculate orbital positions for three bodies
             BallPositions[0] = glm::vec3(0.0f);  // Central body at origin
             // Body 1 orbits in 3D elliptical path
             BallPositions[1].x = S1OrbitRadius1 * cosf(SimulationTime * 1.2f);
             BallPositions[1].y = S1OrbitRadius1 * sinf(SimulationTime * 0.8f);
             BallPositions[1].z = S1OrbitRadius1 * sinf(SimulationTime * 1.2f);
             // Body 2 orbits in different 3D path
             BallPositions[2].x = S1OrbitRadius2 * cosf(SimulationTime * 0.7f + 2.0f);
             BallPositions[2].y = S1OrbitRadius2 * sinf(SimulationTime * 0.5f + 1.0f);
             BallPositions[2].z = S1OrbitRadius2 * -sinf(SimulationTime * 0.7f + 2.0f);
             
             // Set masses for distortion calculation
             BallMasses[0] = S1Mass1;
             BallMasses[1] = S1Mass2;
             BallMasses[2] = S1Mass3;
             
             // Update grid distortion based on body positions
             UpdateCubeGrid(&CubeGrid, BallPositions, BallMasses, 3, S1DistortionStrength, S1DistortionSoftening);
             
             // Handle auto-rotating camera
             if (S1RotateCamera)
             {
                 // Lock camera and rotate around origin
                 Cam.Locked = 1;
                 S1CameraAngle += DeltaTime * 20.0f;
                 
                 Cam.Position.x = S1CameraDistance * cosf(glm::radians(S1CameraAngle));
                 Cam.Position.y = S1CameraDistance * 0.5f;
                 Cam.Position.z = S1CameraDistance * sinf(glm::radians(S1CameraAngle));
             }
             else
             {
                 // Unlock camera for manual control
                 if (Cam.Locked)
                 {
                     glm::vec3 Dir = glm::normalize(glm::vec3(0.0f) - Cam.Position);
                     Cam.Pitch = glm::degrees(asinf(Dir.y));
                     Cam.Yaw = glm::degrees(atan2f(Dir.z, Dir.x));
                     UpdateCameraVectors(&Cam);
                     Cam.FirstMouse = 1;
                 }
                 Cam.Locked = 0;
                 ProcessKeyboard(&Cam, Window, DeltaTime, IsMenuOpen);
             }
        }
        else if (CurrentScene == SCENE_2D_SPACETIME_CURVATURE)
        {
            // Advance simulation
            SimulationTime += DeltaTime * S2OrbitSpeed;
            
            // Two bodies orbit in opposite directions (binary system)
            glm::vec3 Pos1;
            Pos1.x = S2OrbitRadius * cosf(SimulationTime);
            Pos1.y = 0.0f;
            Pos1.z = S2OrbitRadius * sinf(SimulationTime);
            
            glm::vec3 Pos2;
            Pos2.x = S2OrbitRadius * cosf(SimulationTime + (float)M_PI);
            Pos2.y = 0.0f;
            Pos2.z = S2OrbitRadius * sinf(SimulationTime + (float)M_PI);
            
            BallPositions[0] = Pos1;
            BallPositions[1] = Pos2;
            
            // Update spacetime grid curvature
            if (S2ShowMesh)
                UpdateGridCurvature(&SpacetimeMesh, Pos1, S2Mass1 * S2WarpIntensity, Pos2, S2Mass2 * S2WarpIntensity, 80);
            else
                UpdateGridCurvature(&SpacetimeWireframe, Pos1, S2Mass1 * S2WarpIntensity, Pos2, S2Mass2 * S2WarpIntensity, 80);
                
            // Handle auto-rotating camera
            if (S2RotateCamera)
            {
                Cam.Locked = 1;
                S2CameraAngle += DeltaTime * 20.0f;
                
                Cam.Position.x = S2CameraDistance * cosf(glm::radians(S2CameraAngle));
                Cam.Position.y = S2CameraDistance * 0.5f;
                Cam.Position.z = S2CameraDistance * sinf(glm::radians(S2CameraAngle));
            }
            else
            {
                if (Cam.Locked)
                {
                    glm::vec3 Dir = glm::normalize(glm::vec3(0.0f) - Cam.Position);
                    Cam.Pitch = glm::degrees(asinf(Dir.y));
                    Cam.Yaw = glm::degrees(atan2f(Dir.z, Dir.x));
                    UpdateCameraVectors(&Cam);
                    Cam.FirstMouse = 1;
                }
                Cam.Locked = 0;
                ProcessKeyboard(&Cam, Window, DeltaTime, IsMenuOpen);
            }
        }

        //
        // Prepare for rendering
        //

        // Clear screen
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        
        // Setup projection matrix with correct aspect ratio
        int Width, Height;
        glfwGetFramebufferSize(Window, &Width, &Height);
        if (Height == 0) Height = 1; 
        float AspectRatio = (float)Width / (float)Height;
        
        // Setup view matrix (camera transform)
        glm::mat4 View;
        if (Cam.Locked)
        {
            View = glm::lookAt(Cam.Position, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        }
        else
        {
            View = glm::lookAt(Cam.Position, Cam.Position + Cam.Front, Cam.Up);
        }

        glm::mat4 Projection = glm::perspective(glm::radians(45.0f), AspectRatio, 0.1f, 100.0f);
        
        // Light position for Phong shading
        glm::vec3 LightPos = glm::vec3(10.0f, 20.0f, 10.0f);
        
        //
        // Render current scene
        //

        if (CurrentScene == SCENE_3D_ORBITAL_GRAVITY)
        {
            // Draw 3D grid lines
            if (S1ShowGrid)
            {
                glUseProgram(LineProgram);
                glUniformMatrix4fv(glGetUniformLocation(LineProgram, "u_view"), 1, GL_FALSE, glm::value_ptr(View));
                glUniformMatrix4fv(glGetUniformLocation(LineProgram, "u_projection"), 1, GL_FALSE, glm::value_ptr(Projection));
                glUniform3f(glGetUniformLocation(LineProgram, "u_color"), S1GridColor.r, S1GridColor.g, S1GridColor.b);
                glLineWidth(S1GridLineWidth);
                glBindVertexArray(CubeGrid.Vao);
                glDrawElements(GL_LINES, CubeGrid.IndexCount, GL_UNSIGNED_INT, 0);
            }
            
            // Draw spheres with Phong shading
            glUseProgram(PhongProgram);
            glUniformMatrix4fv(glGetUniformLocation(PhongProgram, "u_view"), 1, GL_FALSE, glm::value_ptr(View));
            glUniformMatrix4fv(glGetUniformLocation(PhongProgram, "u_projection"), 1, GL_FALSE, glm::value_ptr(Projection));
            glUniform3f(glGetUniformLocation(PhongProgram, "u_light_pos"), LightPos.x, LightPos.y, LightPos.z);
            glUniform3f(glGetUniformLocation(PhongProgram, "u_view_pos"), Cam.Position.x, Cam.Position.y, Cam.Position.z);
            
            // Create rotation matrix for planet spin
            glm::mat4 BaseRotation = glm::rotate(glm::mat4(1.0f), glm::radians(PlanetRotationAngle), glm::vec3(0.0f, 1.0f, 0.0f));

            // Draw central body (red/pink)
            glm::mat4 Model1 = glm::translate(glm::mat4(1.0f), BallPositions[0]) * BaseRotation;
            glUniformMatrix4fv(glGetUniformLocation(PhongProgram, "u_model"), 1, GL_FALSE, glm::value_ptr(Model1));
            glUniform3f(glGetUniformLocation(PhongProgram, "u_color"), 1.0f, 0.65f, 0.65f);
            glBindVertexArray(Sphere1.Vao);
            glDrawElements(GL_TRIANGLES, Sphere1.IndexCount, GL_UNSIGNED_INT, 0);
            
            // Draw orbiting body 1 (green)
            glm::mat4 Model2 = glm::translate(glm::mat4(1.0f), BallPositions[1]) * BaseRotation;
            glUniformMatrix4fv(glGetUniformLocation(PhongProgram, "u_model"), 1, GL_FALSE, glm::value_ptr(Model2));
            glUniform3f(glGetUniformLocation(PhongProgram, "u_color"), 0.65f, 0.9f, 0.65f);
            glBindVertexArray(Sphere2.Vao);
            glDrawElements(GL_TRIANGLES, Sphere2.IndexCount, GL_UNSIGNED_INT, 0);
            
            // Draw orbiting body 2 (blue)
            glm::mat4 Model3 = glm::translate(glm::mat4(1.0f), BallPositions[2]) * BaseRotation;
            glUniformMatrix4fv(glGetUniformLocation(PhongProgram, "u_model"), 1, GL_FALSE, glm::value_ptr(Model3));
            glUniform3f(glGetUniformLocation(PhongProgram, "u_color"), 0.6f, 0.75f, 1.0f);
            glBindVertexArray(Sphere3.Vao);
            glDrawElements(GL_TRIANGLES, Sphere3.IndexCount, GL_UNSIGNED_INT, 0);
        }
        else if (CurrentScene == SCENE_2D_SPACETIME_CURVATURE)
        {
            // Draw spacetime grid (mesh or wireframe)
            glUseProgram(GridProgram);
            
            glm::mat4 Model = glm::mat4(1.0f);
            glUniformMatrix4fv(glGetUniformLocation(GridProgram, "u_model"), 1, GL_FALSE, glm::value_ptr(Model));
            glUniformMatrix4fv(glGetUniformLocation(GridProgram, "u_view"), 1, GL_FALSE, glm::value_ptr(View));
            glUniformMatrix4fv(glGetUniformLocation(GridProgram, "u_projection"), 1, GL_FALSE, glm::value_ptr(Projection));
            glUniform3f(glGetUniformLocation(GridProgram, "u_light_pos"), LightPos.x, LightPos.y, LightPos.z);
            glUniform3f(glGetUniformLocation(GridProgram, "u_view_pos"), Cam.Position.x, Cam.Position.y, Cam.Position.z);
            glUniform3f(glGetUniformLocation(GridProgram, "u_color"), 0.95f, 0.93f, 0.88f);
            
            if (S2ShowMesh)
            {
                glBindVertexArray(SpacetimeMesh.Vao);
                glDrawElements(GL_TRIANGLES, SpacetimeMesh.IndexCount, GL_UNSIGNED_INT, 0);
            }
            else
            {
                glLineWidth(S2GridLineWidth);
                glBindVertexArray(SpacetimeWireframe.Vao);
                glDrawElements(GL_LINES, SpacetimeWireframe.IndexCount, GL_UNSIGNED_INT, 0);
            }
            
            // Draw two orbiting bodies
            glUseProgram(PhongProgram);
            glUniformMatrix4fv(glGetUniformLocation(PhongProgram, "u_view"), 1, GL_FALSE, glm::value_ptr(View));
            glUniformMatrix4fv(glGetUniformLocation(PhongProgram, "u_projection"), 1, GL_FALSE, glm::value_ptr(Projection));
            glUniform3f(glGetUniformLocation(PhongProgram, "u_light_pos"), LightPos.x, LightPos.y, LightPos.z);
            glUniform3f(glGetUniformLocation(PhongProgram, "u_view_pos"), Cam.Position.x, Cam.Position.y, Cam.Position.z);
            
            glm::mat4 BaseRotation = glm::rotate(glm::mat4(1.0f), glm::radians(PlanetRotationAngle), glm::vec3(0.0f, 1.0f, 0.0f));

            glm::mat4 Model1 = glm::translate(glm::mat4(1.0f), BallPositions[0]) * BaseRotation;
            glUniformMatrix4fv(glGetUniformLocation(PhongProgram, "u_model"), 1, GL_FALSE, glm::value_ptr(Model1));
            glUniform3f(glGetUniformLocation(PhongProgram, "u_color"), S2Sphere1Color.r, S2Sphere1Color.g, S2Sphere1Color.b); 
            glBindVertexArray(Sphere1.Vao);
            glDrawElements(GL_TRIANGLES, Sphere1.IndexCount, GL_UNSIGNED_INT, 0);
            
            glm::mat4 Model2 = glm::translate(glm::mat4(1.0f), BallPositions[1]) * BaseRotation;
            glUniformMatrix4fv(glGetUniformLocation(PhongProgram, "u_model"), 1, GL_FALSE, glm::value_ptr(Model2));
            glUniform3f(glGetUniformLocation(PhongProgram, "u_color"), S2Sphere2Color.r, S2Sphere2Color.g, S2Sphere2Color.b); 
            glBindVertexArray(Sphere2.Vao);
            glDrawElements(GL_TRIANGLES, Sphere2.IndexCount, GL_UNSIGNED_INT, 0);
        }

        //
        // Render ImGui UI
        //

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
        
        if (IsMenuOpen)
        {
            // Setup docking space
            ImGuiDockNodeFlags DockspaceFlags = ImGuiDockNodeFlags_PassthruCentralNode;
            ImGui::DockSpaceOverViewport(0, ImGui::GetMainViewport(), DockspaceFlags);

            // Animate transparency based on user interaction
            float TargetWindowAlpha = 0.95f;
            float TargetOverlayAlpha = 0.7f;
            
            if (ImGui::IsAnyItemActive() || (ImGui::IsWindowFocused() && ImGui::IsMouseDown(0)))
            {
                // Fade out when interacting
                TargetWindowAlpha = 0.3f;
                TargetOverlayAlpha = 0.1f;
            }
            
            // Smooth interpolation
            float AnimSpeed = 8.0f; 
            SmoothWindowAlpha += (TargetWindowAlpha - SmoothWindowAlpha) * AnimSpeed * DeltaTime;
            SmoothOverlayAlpha += (TargetOverlayAlpha - SmoothOverlayAlpha) * AnimSpeed * DeltaTime;
            
            // Draw semi-transparent overlay
            ImGui::GetBackgroundDrawList()->AddRectFilled(
                ImVec2(0, 0), 
                ImVec2((float)Width, (float)Height), 
                IM_COL32(0, 0, 0, (int)(SmoothOverlayAlpha * 255))
            );

            // Main menu window
            ImGui::SetNextWindowBgAlpha(SmoothWindowAlpha);
            ImGui::SetNextWindowPos(ImVec2(Width * 0.5f, Height * 0.5f), ImGuiCond_FirstUseEver, ImVec2(0.5f, 0.5f));
            ImGui::SetNextWindowSize(ImVec2(580, 500), ImGuiCond_FirstUseEver);

            ImGui::Begin("Main Menu", NULL, ImGuiWindowFlags_NoCollapse);
                        
            // Tab bar for scene selection
            if (ImGui::BeginTabBar("SceneTabs"))
            {
                if (ImGui::BeginTabItem("3D Orbital Gravity"))
                {
                    CurrentScene = SCENE_3D_ORBITAL_GRAVITY;
                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem("2D Spacetime Curvature"))
                {
                    CurrentScene = SCENE_2D_SPACETIME_CURVATURE;
                    ImGui::EndTabItem();
                }
                ImGui::EndTabBar();
            }
            
            ImGui::Separator();

            // Scene-specific controls
            if (CurrentScene == SCENE_3D_ORBITAL_GRAVITY)
            {
                ImGui::Text("Orbital Parameters");
                ImGui::SliderFloat("Global Speed", &S1OrbitSpeed, 0.1f, 3.0f);
                ImGui::Spacing();
                
                if (ImGui::CollapsingHeader("Body 1 (Green)"))
                {
                    ImGui::Indent();
                    ImGui::SliderFloat("Orbit Radius##1", &S1OrbitRadius1, 2.0f, 15.0f);
                    ImGui::SliderFloat("Orbit Speed##1", &S1OrbitSpeed1, 0.1f, 2.0f);
                    ImGui::SliderFloat("Orbit Phase##1", &S1OrbitPhase1, 0.0f, 6.28f);
                    ImGui::SliderFloat("Mass##1", &S1Mass2, 0.5f, 5.0f);
                    ImGui::Unindent();
                }
                
                if (ImGui::CollapsingHeader("Body 2 (Blue)"))
                {
                    ImGui::Indent();
                    ImGui::SliderFloat("Orbit Radius##2", &S1OrbitRadius2, 2.0f, 15.0f);
                    ImGui::SliderFloat("Orbit Speed##2", &S1OrbitSpeed2, 0.1f, 2.0f);
                    ImGui::SliderFloat("Orbit Phase##2", &S1OrbitPhase2, 0.0f, 6.28f);
                    ImGui::SliderFloat("Mass##2", &S1Mass3, 0.5f, 5.0f);
                    ImGui::Unindent();
                }
                
                if (ImGui::CollapsingHeader("Central Body (Pink)"))
                {
                    ImGui::Indent();
                    ImGui::SliderFloat("Mass##central", &S1Mass1, 0.5f, 10.0f);
                    ImGui::Unindent();
                }
                
                ImGui::Separator();
                ImGui::Text("Grid & Distortion");
                ImGui::Checkbox("Show Grid", (bool*)&S1ShowGrid);
                if (S1ShowGrid)
                {
                    ImGui::SliderFloat("Grid Line Width", &S1GridLineWidth, 0.5f, 3.0f);
                    ImGui::ColorEdit3("Grid Color", &S1GridColor.r);
                }
                ImGui::SliderFloat("Distortion Strength", &S1DistortionStrength, 0.1f, 5.0f);
                ImGui::SliderFloat("Distortion Softening", &S1DistortionSoftening, 0.1f, 5.0f);
                
                ImGui::Separator();
                ImGui::Text("Visual");
                ImGui::SliderFloat("Planet Rotation Speed", &S1PlanetRotationSpeed, 0.0f, 200.0f);
                
                ImGui::Separator();
                ImGui::Text("Camera");
                int AutoRotate = S1RotateCamera;
                ImGui::Checkbox("Lock & Auto-Revolve Camera", (bool*)&AutoRotate);
                S1RotateCamera = AutoRotate;
                
                if (S1RotateCamera)
                {
                    ImGui::SliderFloat("Camera Distance", &S1CameraDistance, 15.0f, 60.0f);
                }

                ImGui::Checkbox("Show Crosshair", (bool*)&ShowCrosshair);
            }
            else if (CurrentScene == SCENE_2D_SPACETIME_CURVATURE)
            {
                ImGui::Text("Binary System");
                ImGui::SliderFloat("Orbit Radius", &S2OrbitRadius, 2.0f, 10.0f);
                ImGui::SliderFloat("Orbit Speed", &S2OrbitSpeed, 0.1f, 3.0f);
                ImGui::Spacing();
                
                if (ImGui::CollapsingHeader("Body 1 (Red)"))
                {
                    ImGui::Indent();
                    ImGui::SliderFloat("Mass##S2M1", &S2Mass1, 0.5f, 5.0f);
                    ImGui::ColorEdit3("Color##S2C1", &S2Sphere1Color.r);
                    ImGui::Unindent();
                }
                
                if (ImGui::CollapsingHeader("Body 2 (Blue)"))
                {
                    ImGui::Indent();
                    ImGui::SliderFloat("Mass##S2M2", &S2Mass2, 0.5f, 5.0f);
                    ImGui::ColorEdit3("Color##S2C2", &S2Sphere2Color.r);
                    ImGui::Unindent();
                }
                
                ImGui::Separator();
                ImGui::Text("Spacetime Fabric");
                ImGui::SliderFloat("Warp Intensity", &S2WarpIntensity, 0.1f, 3.0f);
                int ShowMeshBool = S2ShowMesh;
                ImGui::Checkbox("Show Solid Mesh", (bool*)&ShowMeshBool);
                S2ShowMesh = ShowMeshBool;
                
                if (!S2ShowMesh)
                {
                    ImGui::SliderFloat("Grid Line Width", &S2GridLineWidth, 0.5f, 5.0f);
                }
                
                ImGui::Separator();
                ImGui::Text("Visual");
                ImGui::SliderFloat("Planet Rotation Speed", &S2PlanetRotationSpeed, 0.0f, 200.0f);
                
                ImGui::Separator();
                ImGui::Text("Camera");
                int AutoRotate = S2RotateCamera;
                ImGui::Checkbox("Lock & Auto-Revolve Camera", (bool*)&AutoRotate);
                S2RotateCamera = AutoRotate;
                
                if (S2RotateCamera)
                {
                    ImGui::SliderFloat("Camera Distance", &S2CameraDistance, 10.0f, 60.0f);
                }

                ImGui::Checkbox("Show Crosshair", (bool*)&ShowCrosshair);
            }
            
            // Info footer
            ImGui::Separator();
            ImGui::Text("Press ESC to Close Menu");
            ImGui::Text("Press F11 for Fullscreen");
            ImGui::Text("FPS: %.1f", IO->Framerate);
            
            ImGui::End();
        }
        else
        {
            // Show minimal overlay when menu is closed
            ImGui::SetNextWindowPos(ImVec2(10, 10));
            ImGui::Begin("Overlay", NULL, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoNav);
            ImGui::Text("Press ESC for Menu | F11 for Fullscreen");
            ImGui::End();
        }

        // Draw crosshair
        if (ShowCrosshair && !IsMenuOpen)
        {
            float CrosshairSize = 12.0f;
            float CrosshairThickness = 2.0f;
            ImVec2 Center = ImVec2(Width * 0.5f, Height * 0.5f);
            ImU32 CrosshairColor = IM_COL32(255, 255, 255, 255);
            
            ImDrawList* DrawList = ImGui::GetForegroundDrawList();
            // Horizontal line
            DrawList->AddLine(
                ImVec2(Center.x - CrosshairSize, Center.y),
                ImVec2(Center.x + CrosshairSize, Center.y),
                CrosshairColor, CrosshairThickness
            );
            // Vertical line
            DrawList->AddLine(
                ImVec2(Center.x, Center.y - CrosshairSize),
                ImVec2(Center.x, Center.y + CrosshairSize),
                CrosshairColor, CrosshairThickness
            );
        }

        // Render ImGui draw data
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        
        glfwSwapBuffers(Window);
    }
    
    //
    // Cleanup
    //

    // Free CPU memory
    free(CubeGrid.Vertices);
    free(CubeGrid.OriginalPositions);
    free(CubeGrid.Indices);
    free(SpacetimeMesh.Vertices);
    free(SpacetimeMesh.Normals);
    free(SpacetimeMesh.Indices);
    free(SpacetimeWireframe.Vertices);
    free(SpacetimeWireframe.Normals);
    free(SpacetimeWireframe.Indices);
    free(Sphere1.Vertices);
    free(Sphere1.Normals);
    free(Sphere1.Indices);
    free(Sphere2.Vertices);
    free(Sphere2.Normals);
    free(Sphere2.Indices);
    free(Sphere3.Vertices);
    free(Sphere3.Normals);
    free(Sphere3.Indices);
    
    // Delete GPU resources
    glDeleteVertexArrays(1, &CubeGrid.Vao);
    glDeleteBuffers(1, &CubeGrid.Vbo);
    glDeleteBuffers(1, &CubeGrid.Ebo);
    
    glDeleteVertexArrays(1, &SpacetimeMesh.Vao);
    glDeleteBuffers(1, &SpacetimeMesh.Vbo);
    glDeleteBuffers(1, &SpacetimeMesh.Nbo);
    glDeleteBuffers(1, &SpacetimeMesh.Ebo);
    
    glDeleteVertexArrays(1, &SpacetimeWireframe.Vao);
    glDeleteBuffers(1, &SpacetimeWireframe.Vbo);
    glDeleteBuffers(1, &SpacetimeWireframe.Nbo);
    glDeleteBuffers(1, &SpacetimeWireframe.Ebo);
    
    glDeleteVertexArrays(1, &Sphere1.Vao);
    glDeleteBuffers(1, &Sphere1.Vbo);
    glDeleteBuffers(1, &Sphere1.Nbo);
    glDeleteBuffers(1, &Sphere1.Ebo);
    
    glDeleteVertexArrays(1, &Sphere2.Vao);
    glDeleteBuffers(1, &Sphere2.Vbo);
    glDeleteBuffers(1, &Sphere2.Nbo);
    glDeleteBuffers(1, &Sphere2.Ebo);
    
    glDeleteVertexArrays(1, &Sphere3.Vao);
    glDeleteBuffers(1, &Sphere3.Vbo);
    glDeleteBuffers(1, &Sphere3.Nbo);
    glDeleteBuffers(1, &Sphere3.Ebo);
    
    // Shutdown ImGui and GLFW
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    
    glfwDestroyWindow(Window);
    glfwTerminate();
    
    return 0;
}