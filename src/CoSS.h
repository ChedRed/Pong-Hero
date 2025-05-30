//   ____________________________________
//  |   _____           _____    _____   |
//  |  |  ___|   ___   |  ___|  |  ___|  |
//  |  | |___   | _ |  |___  |  |___  |  |
//  |  |_____|  |___|  |_____|  |_____|  |
//  |____________________________________|
//    Collection of SDL Simplifications:
//
//  -  A collection of tools designed to aid the developer in
//     utilizing the new SDL_GPU system with ease. If a part of
//     SDL3 confuses me, then I add a simplification here.
//
//  -  Copyright (c) 2025 Ryan Chou
//

#include <SDL3/SDL.h>
#include <cstdlib>
#include <any>



/** A struct with a 2D position and color.
*
* \param Position two floats defining the X and Y position.
*
* \param Color four floats defining the RGBA values.
*/
typedef struct{
    float position[2];
    float color[4];
} CoSS_Vertex;

/** A struct with a 2D position.
*
* \param x the X position.
*
* \param y the Y position.
*/
typedef struct{
    float position[2];
} CoSS_Point;

/** A struct with info for CoSS_UploadGPU.
*
* \param BufferUsage a Uint32 defined by SDL_GPU_BUFFERUSAGE.
*
* \param Cycling wether or not to use cycling provided by SDL.
*/
typedef struct{
    SDL_GPUBufferUsageFlags BufferUsage;
    bool Cycling;
} CoSS_UploadGPUInfo;

/** A struct with info for CoSS_CreateShader.
*
* \param ShaderFormat a Uint32 defined by SDL_GPU_SHADERFORMAT.
*
* \param ShaderStage an enum defined by SDL_GPU_SHADERSTAGE.
*/
typedef struct{
    SDL_GPUShaderFormat ShaderFormat;
    SDL_GPUShaderStage ShaderStage;
} CoSS_CreateShaderInfo;

/** Uploads data to the GPU.
*
* \param Data the data to upload.
*
* \param Device the GPU device from SDL.
*
* \param Info the info used for CoSS_UploadGPU.
*/
SDL_GPUBuffer * CoSS_UploadGPU(void * Data, Uint32 Size, SDL_GPUDevice * Device, CoSS_UploadGPUInfo * Info, SDL_GPUBuffer * Buffer = nullptr);

/** Creates a shader for the GPU.
*
* \param Path the path to the shader file.
*
* \param Device the GPU device from SDL.
*
* \param Info the info used for CoSS_CreateShader.
*/
SDL_GPUShader * CoSS_CreateShader(const char * Path, SDL_GPUDevice * Device, SDL_GPUShaderStage ShaderStage);

void CoSS_TransformPointsToShader(CoSS_Point Points[], int ArraySize, SDL_FRect Viewport);

void CoSS_TransformVerticesToShader(CoSS_Vertex Vertices[], int ArraySize, SDL_FRect Viewport);
