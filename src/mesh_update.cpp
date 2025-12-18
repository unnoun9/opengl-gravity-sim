#include <glad/glad.h>
#include "mesh.h"

// Update 3D grid vertices based on mass positions (gravitational distortion effect)
void UpdateCubeGrid(mesh* Mesh, glm::vec3* BallPositions, float* BallMasses, int BallCount, float DistortionStrength, float DistortionSoftening)
{
    // For each vertex in the grid
    for (int I = 0; I < Mesh->VertexCount; ++I)
    {
        glm::vec3 OriginalPos = Mesh->OriginalPositions[I];
        glm::vec3 TotalDisplacement = glm::vec3(0.0f);
        
        // Accumulate displacement from all masses
        for (int B = 0; B < BallCount; ++B)
        {
            glm::vec3 VectorToMass = BallPositions[B] - OriginalPos;
            float Dist = glm::length(VectorToMass);
            
            if (Dist > 0.001f)  // Avoid division by zero
            {
                // Pull vertex toward mass with inverse square falloff
                glm::vec3 DirectionToMass = VectorToMass / Dist;
                float DisplacementScalar = BallMasses[B] * DistortionStrength / (Dist + DistortionSoftening);
                TotalDisplacement += DirectionToMass * DisplacementScalar;
            }
        }
        
        // Apply displacement to original position
        Mesh->Vertices[I] = OriginalPos + TotalDisplacement;
    }
    
    // Upload updated vertices to GPU
    glBindBuffer(GL_ARRAY_BUFFER, Mesh->Vbo);
    glBufferSubData(GL_ARRAY_BUFFER, 0, Mesh->VertexCount * sizeof(glm::vec3), Mesh->Vertices);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

// Update 2D grid to show spacetime curvature from two masses
void UpdateGridCurvature(mesh* Mesh, glm::vec3 Pos1, float Mass1, glm::vec3 Pos2, float Mass2, int Resolution)
{
    // Update vertex heights based on distance to masses
    for (int I = 0; I < Mesh->VertexCount; ++I)
    {
        glm::vec3* Vertex = &Mesh->Vertices[I];
        glm::vec2 Pos2D;
        Pos2D.x = Vertex->x;
        Pos2D.y = Vertex->z;
        
        glm::vec2 Mass1_2D;
        Mass1_2D.x = Pos1.x;
        Mass1_2D.y = Pos1.z;
        
        glm::vec2 Mass2_2D;
        Mass2_2D.x = Pos2.x;
        Mass2_2D.y = Pos2.z;
        
        float Dist1 = glm::length(Pos2D - Mass1_2D);
        float Dist2 = glm::length(Pos2D - Mass2_2D);
        
        float Curvature1 = -Mass1 / (Dist1 * Dist1 + 0.5f);
        float Curvature2 = -Mass2 / (Dist2 * Dist2 + 0.5f);
        
        Vertex->y = Curvature1 + Curvature2;
    }
    
    // Recalculate normals for proper lighting
    for (int I = 0; I < Mesh->NormalCount; ++I)
    {
        int X = I % (Resolution + 1);
        int Z = I / (Resolution + 1);
        
        glm::vec3 TangentX;
        TangentX.x = 1.0f;
        TangentX.y = 0.0f;
        TangentX.z = 0.0f;
        
        glm::vec3 TangentZ;
        TangentZ.x = 0.0f;
        TangentZ.y = 0.0f;
        TangentZ.z = 1.0f;
        
        if (X < Resolution)
        {
            TangentX = Mesh->Vertices[I + 1] - Mesh->Vertices[I];
        }
        
        if (Z < Resolution)
        {
            TangentZ = Mesh->Vertices[I + Resolution + 1] - Mesh->Vertices[I];
        }
        
        Mesh->Normals[I] = glm::normalize(glm::cross(TangentX, TangentZ));
    }
    
    // Upload updated data to GPU
    glBindBuffer(GL_ARRAY_BUFFER, Mesh->Vbo);
    glBufferSubData(GL_ARRAY_BUFFER, 0, Mesh->VertexCount * sizeof(glm::vec3), Mesh->Vertices);
    
    glBindBuffer(GL_ARRAY_BUFFER, Mesh->Nbo);
    glBufferSubData(GL_ARRAY_BUFFER, 0, Mesh->NormalCount * sizeof(glm::vec3), Mesh->Normals);
}
