#include <glad/glad.h>
#include <stdio.h>
#include <stdlib.h>
#include "shader.h"

char* ReadShaderFile(const char* FilePath)
{
    FILE* File = fopen(FilePath, "rb");
    if (!File)
    {
        printf("Failed to open shader file: %s\n", FilePath);
        return NULL;
    }
    
    fseek(File, 0, SEEK_END);
    long FileSize = ftell(File);
    fseek(File, 0, SEEK_SET);
    
    char* Buffer = (char*)malloc(FileSize + 1);
    if (!Buffer)
    {
        printf("Failed to allocate memory for shader file: %s\n", FilePath);
        fclose(File);
        return NULL;
    }
    
    size_t BytesRead = fread(Buffer, 1, FileSize, File);
    Buffer[BytesRead] = '\0';
    
    fclose(File);
    return Buffer;
}

unsigned int CompileShader(unsigned int Type, char* Source)
{
    unsigned int Shader = glCreateShader(Type);
    glShaderSource(Shader, 1, &Source, NULL);
    glCompileShader(Shader);
    
    int Success;
    glGetShaderiv(Shader, GL_COMPILE_STATUS, &Success);
    if (!Success)
    {
        char InfoLog[512];
        glGetShaderInfoLog(Shader, 512, NULL, InfoLog);
        printf("Shader compilation failed: %s\n", InfoLog);
    }
    
    return Shader;
}

unsigned int CreateShaderProgram(char* VsSource, char* FsSource)
{
    unsigned int Vs = CompileShader(GL_VERTEX_SHADER, VsSource);
    unsigned int Fs = CompileShader(GL_FRAGMENT_SHADER, FsSource);
    
    unsigned int Program = glCreateProgram();
    glAttachShader(Program, Vs);
    glAttachShader(Program, Fs);
    glLinkProgram(Program);
    
    int Success;
    glGetProgramiv(Program, GL_LINK_STATUS, &Success);
    if (!Success)
    {
        char InfoLog[512];
        glGetProgramInfoLog(Program, 512, NULL, InfoLog);
        printf("Program linking failed: %s\n", InfoLog);
    }
    
    glDeleteShader(Vs);
    glDeleteShader(Fs);
    
    return Program;
}