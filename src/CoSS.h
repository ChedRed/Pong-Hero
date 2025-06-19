//
//   ____________________________________
//  |   _____           _____    _____   |
//  |  |  ___|   ___   |  ___|  |  ___|  |
//  |  | |___   | _ |  |___  |  |___  |  |
//  |  |_____|  |___|  |_____|  |_____|  |
//  |____________________________________|
//    Collection of SDL Simplifications:
//
//  -  A collection of tools designed to aid the developer in
//     utilizing the new SDL3 GPU API system with ease.
//     If any part of the API confuses me, then I simplify it here.
//
//  -  Copyright (c) 2025 Ryan Chou
//

#include <SDL3/SDL.h>
#include <SDL3/SDL_gpu.h>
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
* \param Position two floats defining the X and Y position.
*/
typedef struct{
    float position[2];
} CoSS_Point;


/** A struct with an RGBA color.
*
* \param Position four floats defining the RGBA components of a color.
*/
typedef struct{
    float color[4];
} CoSS_Color;


/** A struct with a 4D position.
*
* \param Position four floats defining the X and Y position, as well as width and height.
*/
typedef struct{
    float position[4];
} CoSS_Viewport;


/** A struct designed to hold data.
*
* \param Data the data to transport.
*
* \param Size the size of the data.
*
* \param Offset the offset in memory that the data should be placed.
*/
typedef struct{
    void * Data;
    Uint32 Size;
    Uint32 Offset;
} CoSS_Packet;


/** A struct with info for CoSS_UploadGPU.
*
* \param BufferUsage a Uint32 defined by SDL_GPU_BUFFERUSAGE.
*
* \param Cycling wether or not to use cycling provided by SDL.
*/
typedef struct{
    SDL_GPUBufferUsageFlags BufferUsage;
    bool Cycling;
} CoSS_UploadGPUBufferInfo;


typedef struct{
    SDL_GPUBuffer * Buffer;
    CoSS_Packet * Packets;
} CoSS_UpdateGPUBufferInfo;


/** A struct with info for CoSS_UploadGPU.
*
* \param TextureInfo the info used by CoSS_UploadGPU.
*
* \param Cycling wether or not to use cycling provided by SDL.
*/
typedef struct{
    SDL_GPUTextureCreateInfo * TextureInfo;
    bool Cycling;
} CoSS_UploadGPUTextureInfo;


/** A struct with info for CoSS_CreateShader.
*
* \param ShaderFormat a Uint32 defined by SDL_GPU_SHADERFORMAT.
*
* \param ShaderStage an enum defined by SDL_GPU_SHADERSTAGE.
*/
typedef struct{
    Uint32 UniformCount;
    SDL_GPUShaderFormat ShaderFormat;
    SDL_GPUShaderStage ShaderStage;
} CoSS_CreateShaderInfo;


/** A struct with info for CoSS_CreatePipeline.
*
* \param ShaderFormat a Uint32 defined by SDL_GPU_SHADERFORMAT.
*
* \param ShaderStage an enum defined by SDL_GPU_SHADERSTAGE.
*/
typedef struct{
    SDL_GPUVertexBufferDescription * VertexBufferDescription;
    Uint32 VertexBufferSize;
    SDL_GPUVertexAttribute * VertexAttributes;
    Uint32 VertexAttributeSize;
    SDL_GPUShader * VertexShader;
    SDL_GPUShader * FragmentShader;
    SDL_GPUPrimitiveType PrimitiveType;
    SDL_GPUGraphicsPipelineTargetInfo PipelineTarget;
} CoSS_CreatePipelineInfo;


/* */
inline struct {
    CoSS_UploadGPUBufferInfo VertexCycling = {.BufferUsage=SDL_GPU_BUFFERUSAGE_VERTEX, .Cycling=true};
    CoSS_UploadGPUBufferInfo VertexNoCycle = {.BufferUsage=SDL_GPU_BUFFERUSAGE_VERTEX, .Cycling=false};
    CoSS_UploadGPUBufferInfo UniformCycling = {.BufferUsage=SDL_GPU_BUFFERUSAGE_GRAPHICS_STORAGE_READ, .Cycling=true};
    CoSS_UploadGPUBufferInfo UniformNoCycle = {.BufferUsage=SDL_GPU_BUFFERUSAGE_GRAPHICS_STORAGE_READ, .Cycling=false};
} CoSS_UploadGPUInfoGeneric;


/** Uploads data to the GPU.
*
* \param Device the GPU device from SDL.
*
* \param Data the data to upload.
*
* \param Size the size of the data.
*
* \param Info the info used for CoSS_UploadGPU.
*
* \param Buffer the buffer to be modified.
*/
SDL_GPUBuffer * CoSS_UploadGPUBuffer(SDL_GPUDevice * Device, void * Data, Uint32 Size, CoSS_UploadGPUBufferInfo * BufferInfo, SDL_GPUBuffer * Buffer = nullptr);


/** Updates data on the GPU.
*
* \param Data the data to upload.
*
* \param Device the GPU device from SDL.
*
* \param Info the info used for CoSS_UploadGPU.
*
* \param Buffer the buffer to be modified.
*/
bool CoSS_UpdateGPUBuffer(SDL_GPUDevice * Device, SDL_GPUBuffer * Buffer, CoSS_Packet * Packets);


/** Uploads data to the GPU.
*
* \param Data the data to upload.
*
* \param Size the size of the data.
*
* \param Device the GPU device from SDL.
*
* \param TextureInfo the texture to be modified.
*/
SDL_GPUTexture * CoSS_UploadGPUTexture(void * Data, Uint32 Size, SDL_GPUDevice * Device, CoSS_UploadGPUTextureInfo * TextureInfo, SDL_GPUTexture * Texture = nullptr);


/** Creates a shader for the GPU.
*
* \param Path the path to the shader file.
*
* \param Device the GPU device from SDL.
*
* \param Info the info used for CoSS_CreateShader.
*/
SDL_GPUShader * CoSS_CreateShader(const char * Path, SDL_GPUDevice * Device, CoSS_CreateShaderInfo * CoSShaderInfo);


/** Creates a shader for the GPU.
*
* \param Device the GPU device from SDL.
*
* \param Info the info used for CoSS_CreatePipeline.
*/
SDL_GPUGraphicsPipeline * CoSS_CreatePipeline(SDL_GPUDevice * Device, CoSS_CreatePipelineInfo * CoSSPipelineInfo);
