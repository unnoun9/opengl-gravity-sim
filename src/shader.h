#ifndef SHADER_H
#define SHADER_H

// Read shader source code from file
char* ReadShaderFile(const char* FilePath);

// Compile a shader from source code
unsigned int CompileShader(unsigned int Type, char* Source);

// Create a shader program from vertex and fragment shaders
unsigned int CreateShaderProgram(char* VsSource, char* FsSource);

#endif