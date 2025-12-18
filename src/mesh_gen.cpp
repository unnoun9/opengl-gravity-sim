#include <glad/glad.h>
#include "mesh.h"

void CreateSphere(mesh* Mesh, float Radius, int Segments)
{
    // Calculate total vertices and indices needed
    int TotalVertices = (Segments + 1) * (Segments + 1);
    int TotalIndices = Segments * Segments * 6;
    
    Mesh->Vertices = (glm::vec3*)malloc(TotalVertices * sizeof(glm::vec3));
    Mesh->Normals = (glm::vec3*)malloc(TotalVertices * sizeof(glm::vec3)); 
    Mesh->Indices = (unsigned int*)malloc(TotalIndices * sizeof(unsigned int));
    
    Mesh->VertexCount = 0;
    Mesh->NormalCount = 0;
    Mesh->IndexCount = 0;
    
    // Generate vertices using latitude/longitude approach
    for (int Lat = 0; Lat <= Segments; ++Lat)
    {
        float Theta = Lat * (float)M_PI / Segments;
        float SinTheta = sinf(Theta);
        float CosTheta = cosf(Theta);
        
        for (int Lon = 0; Lon <= Segments; ++Lon)
        {
            float Phi = Lon * 2.0f * (float)M_PI / Segments;
            float SinPhi = sinf(Phi);
            float CosPhi = cosf(Phi);
            
            glm::vec3 Position;
            Position.x = Radius * SinTheta * CosPhi;
            Position.y = Radius * CosTheta;
            Position.z = Radius * SinTheta * SinPhi;
            
            glm::vec3 Normal = glm::normalize(Position); 
            
            Mesh->Vertices[Mesh->VertexCount++] = Position;
            Mesh->Normals[Mesh->NormalCount++] = Normal;
        }
    }
    
    // Generate triangle indices for quad faces
    for (int Lat = 0; Lat < Segments; ++Lat)
    {
        for (int Lon = 0; Lon < Segments; ++Lon)
        {
            int First = Lat * (Segments + 1) + Lon;
            int Second = First + Segments + 1;
            
            Mesh->Indices[Mesh->IndexCount++] = First;
            Mesh->Indices[Mesh->IndexCount++] = Second;
            Mesh->Indices[Mesh->IndexCount++] = First + 1;
            
            Mesh->Indices[Mesh->IndexCount++] = Second;
            Mesh->Indices[Mesh->IndexCount++] = Second + 1;
            Mesh->Indices[Mesh->IndexCount++] = First + 1;
        }
    }
    
    // Upload to GPU buffers
    glGenVertexArrays(1, &Mesh->Vao);
    glGenBuffers(1, &Mesh->Vbo);
    glGenBuffers(1, &Mesh->Nbo); 
    glGenBuffers(1, &Mesh->Ebo);
    
    glBindVertexArray(Mesh->Vao);
    
    glBindBuffer(GL_ARRAY_BUFFER, Mesh->Vbo);
    glBufferData(GL_ARRAY_BUFFER, Mesh->VertexCount * sizeof(glm::vec3), Mesh->Vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(0);
    
    glBindBuffer(GL_ARRAY_BUFFER, Mesh->Nbo);
    glBufferData(GL_ARRAY_BUFFER, Mesh->NormalCount * sizeof(glm::vec3), Mesh->Normals, GL_STATIC_DRAW);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(1);
    
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, Mesh->Ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, Mesh->IndexCount * sizeof(unsigned int), Mesh->Indices, GL_STATIC_DRAW);
    
    glBindVertexArray(0);
}

void CreateCubeGrid(mesh* Mesh, float Size, int Divisions)
{
    // Calculate grid dimensions
    int Dim = Divisions + 1; 
    Mesh->VertexCount = Dim * Dim * Dim;
    
    int MaxIndices = Divisions * Dim * Dim * 3 * 2;
    
    Mesh->Vertices = (glm::vec3*)malloc(Mesh->VertexCount * sizeof(glm::vec3));
    Mesh->OriginalPositions = (glm::vec3*)malloc(Mesh->VertexCount * sizeof(glm::vec3));
    Mesh->Indices = (unsigned int*)malloc(MaxIndices * sizeof(unsigned int));
    
    Mesh->IndexCount = 0;
    
    float HalfSize = Size / 2.0f;
    float Step = Size / Divisions;
    
    // Generate grid vertices in 3D space
    int VertexIdx = 0;
    for (int K = 0; K <= Divisions; ++K)
    {
        for (int J = 0; J <= Divisions; ++J) 
        {
            for (int I = 0; I <= Divisions; ++I) 
            {
                glm::vec3 Pos = glm::vec3(
                    -HalfSize + I * Step,
                    -HalfSize + J * Step,
                    -HalfSize + K * Step
                );
                Mesh->Vertices[VertexIdx] = Pos;
                Mesh->OriginalPositions[VertexIdx] = Pos;
                VertexIdx++;
            }
        }
    }
    
    // Generate line indices connecting adjacent vertices
    for (int K = 0; K <= Divisions; ++K)
    {
        for (int J = 0; J <= Divisions; ++J)
        {
            for (int I = 0; I <= Divisions; ++I)
            {
                unsigned int CurrentIdx = GetGridIndex(I, J, K, Divisions);
                
                // Connect to neighbor in X direction
                if (I < Divisions)
                {
                    Mesh->Indices[Mesh->IndexCount++] = CurrentIdx;
                    Mesh->Indices[Mesh->IndexCount++] = GetGridIndex(I + 1, J, K, Divisions);
                }
                // Connect to neighbor in Y direction
                if (J < Divisions)
                {
                    Mesh->Indices[Mesh->IndexCount++] = CurrentIdx;
                    Mesh->Indices[Mesh->IndexCount++] = GetGridIndex(I, J + 1, K, Divisions);
                }
                // Connect to neighbor in Z direction
                if (K < Divisions)
                {
                    Mesh->Indices[Mesh->IndexCount++] = CurrentIdx;
                    Mesh->Indices[Mesh->IndexCount++] = GetGridIndex(I, J, K + 1, Divisions);
                }
            }
        }
    }
    
    // Upload to GPU (using DYNAMIC_DRAW since vertices will be updated)
    glGenVertexArrays(1, &Mesh->Vao);
    glGenBuffers(1, &Mesh->Vbo);
    glGenBuffers(1, &Mesh->Ebo);
    
    glBindVertexArray(Mesh->Vao);
    
    glBindBuffer(GL_ARRAY_BUFFER, Mesh->Vbo);
    glBufferData(GL_ARRAY_BUFFER, Mesh->VertexCount * sizeof(glm::vec3), Mesh->Vertices, GL_DYNAMIC_DRAW); 
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(0);
    
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, Mesh->Ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, Mesh->IndexCount * sizeof(unsigned int), Mesh->Indices, GL_STATIC_DRAW);
    
    glBindVertexArray(0);
}

void CreateSpacetimeGrid(mesh* Mesh, float Size, int Resolution)
{
    // Calculate total vertices and indices
    int TotalVertices = (Resolution + 1) * (Resolution + 1);
    int TotalIndices = Resolution * Resolution * 6;
    
    Mesh->Vertices = (glm::vec3*)malloc(TotalVertices * sizeof(glm::vec3));
    Mesh->Normals = (glm::vec3*)malloc(TotalVertices * sizeof(glm::vec3));
    Mesh->Indices = (unsigned int*)malloc(TotalIndices * sizeof(unsigned int));
    
    Mesh->VertexCount = 0;
    Mesh->NormalCount = 0;
    Mesh->IndexCount = 0;
    
    float Step = Size / Resolution;
    
    // Generate flat grid vertices
    for (int I = 0; I <= Resolution; ++I)
    {
        for (int J = 0; J <= Resolution; ++J)
        {
            float PX = -Size / 2.0f + J * Step;
            float PZ = -Size / 2.0f + I * Step;
            
            glm::vec3 Position;
            Position.x = PX;
            Position.y = 0.0f;
            Position.z = PZ;
            
            glm::vec3 Normal;
            Normal.x = 0.0f;
            Normal.y = 1.0f;
            Normal.z = 0.0f;
            
            Mesh->Vertices[Mesh->VertexCount++] = Position;
            Mesh->Normals[Mesh->NormalCount++] = Normal;
        }
    }
    
    // Generate triangle indices for quad faces
    for (int I = 0; I < Resolution; ++I)
    {
        for (int J = 0; J < Resolution; ++J)
        {
            int TopLeft = I * (Resolution + 1) + J;
            int TopRight = TopLeft + 1;
            int BottomLeft = (I + 1) * (Resolution + 1) + J;
            int BottomRight = BottomLeft + 1;
            
            Mesh->Indices[Mesh->IndexCount++] = TopLeft;
            Mesh->Indices[Mesh->IndexCount++] = BottomLeft;
            Mesh->Indices[Mesh->IndexCount++] = TopRight;
            
            Mesh->Indices[Mesh->IndexCount++] = TopRight;
            Mesh->Indices[Mesh->IndexCount++] = BottomLeft;
            Mesh->Indices[Mesh->IndexCount++] = BottomRight;
        }
    }
    
    // Upload to GPU with DYNAMIC_DRAW for updates
    glGenVertexArrays(1, &Mesh->Vao);
    glGenBuffers(1, &Mesh->Vbo);
    glGenBuffers(1, &Mesh->Nbo);
    glGenBuffers(1, &Mesh->Ebo);
    
    glBindVertexArray(Mesh->Vao);
    
    glBindBuffer(GL_ARRAY_BUFFER, Mesh->Vbo);
    glBufferData(GL_ARRAY_BUFFER, Mesh->VertexCount * sizeof(glm::vec3), Mesh->Vertices, GL_DYNAMIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(0);
    
    glBindBuffer(GL_ARRAY_BUFFER, Mesh->Nbo);
    glBufferData(GL_ARRAY_BUFFER, Mesh->NormalCount * sizeof(glm::vec3), Mesh->Normals, GL_DYNAMIC_DRAW);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(1);
    
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, Mesh->Ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, Mesh->IndexCount * sizeof(unsigned int), Mesh->Indices, GL_STATIC_DRAW);
    
    glBindVertexArray(0);
}

void CreateGridLines(mesh* Mesh, float Size, int Resolution)
{
    // Calculate total vertices and indices
    int TotalVertices = (Resolution + 1) * (Resolution + 1);
    int TotalIndices = 2 * (Resolution + 1) * Resolution * 2;
    
    Mesh->Vertices = (glm::vec3*)malloc(TotalVertices * sizeof(glm::vec3));
    Mesh->Normals = (glm::vec3*)malloc(TotalVertices * sizeof(glm::vec3));
    Mesh->Indices = (unsigned int*)malloc(TotalIndices * sizeof(unsigned int));
    
    Mesh->VertexCount = 0;
    Mesh->NormalCount = 0;
    Mesh->IndexCount = 0;
    
    float Step = Size / Resolution;
    
    // Generate vertices
    for (int I = 0; I <= Resolution; ++I)
    {
        for (int J = 0; J <= Resolution; ++J)
        {
            float PX = -Size / 2.0f + J * Step;
            float PZ = -Size / 2.0f + I * Step;
            
            glm::vec3 Position;
            Position.x = PX;
            Position.y = 0.0f;
            Position.z = PZ;
            
            glm::vec3 Normal;
            Normal.x = 0.0f;
            Normal.y = 1.0f;
            Normal.z = 0.0f;
            
            Mesh->Vertices[Mesh->VertexCount++] = Position;
            Mesh->Normals[Mesh->NormalCount++] = Normal;
        }
    }
    
    // Generate horizontal line indices
    for (int I = 0; I <= Resolution; ++I)
    {
        for (int J = 0; J < Resolution; ++J)
        {
            int Idx = I * (Resolution + 1) + J;
            Mesh->Indices[Mesh->IndexCount++] = Idx;
            Mesh->Indices[Mesh->IndexCount++] = Idx + 1;
        }
    }
    
    // Generate vertical line indices
    for (int J = 0; J <= Resolution; ++J)
    {
        for (int I = 0; I < Resolution; ++I)
        {
            int Idx = I * (Resolution + 1) + J;
            Mesh->Indices[Mesh->IndexCount++] = Idx;
            Mesh->Indices[Mesh->IndexCount++] = Idx + Resolution + 1;
        }
    }
    
    // Upload to GPU
    glGenVertexArrays(1, &Mesh->Vao);
    glGenBuffers(1, &Mesh->Vbo);
    glGenBuffers(1, &Mesh->Nbo);
    glGenBuffers(1, &Mesh->Ebo);
    
    glBindVertexArray(Mesh->Vao);
    
    glBindBuffer(GL_ARRAY_BUFFER, Mesh->Vbo);
    glBufferData(GL_ARRAY_BUFFER, Mesh->VertexCount * sizeof(glm::vec3), Mesh->Vertices, GL_DYNAMIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(0);
    
    glBindBuffer(GL_ARRAY_BUFFER, Mesh->Nbo);
    glBufferData(GL_ARRAY_BUFFER, Mesh->NormalCount * sizeof(glm::vec3), Mesh->Normals, GL_DYNAMIC_DRAW);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(1);
    
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, Mesh->Ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, Mesh->IndexCount * sizeof(unsigned int), Mesh->Indices, GL_STATIC_DRAW);
    
    glBindVertexArray(0);
}