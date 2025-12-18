#ifndef MESH_H
#define MESH_H

#include "shared.h"

// Generate a UV sphere mesh
void CreateSphere(mesh* Mesh, float Radius, int Segments);

// Generate a 3D grid of lines (for showing spacetime distortion)
void CreateCubeGrid(mesh* Mesh, float Size, int Divisions);

// Generate a 2D grid mesh (for spacetime fabric visualization)
void CreateSpacetimeGrid(mesh* Mesh, float Size, int Resolution);

// Generate line wireframe for 2D grid
void CreateGridLines(mesh* Mesh, float Size, int Resolution);

// Update 3D grid vertices based on mass positions (gravitational distortion effect)
void UpdateCubeGrid(mesh* Mesh, glm::vec3* BallPositions, float* BallMasses, int BallCount, float DistortionStrength, float DistortionSoftening);

// Update 2D grid to show spacetime curvature from two masses
void UpdateGridCurvature(mesh* Mesh, glm::vec3 Pos1, float Mass1, glm::vec3 Pos2, float Mass2, int Resolution);


#endif