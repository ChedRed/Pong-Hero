#include "CoSS.h"
#include <SDL3/SDL_stdinc.h>


SDL_GPUBuffer * CoSS_UploadGPU(void * Data, Uint32 Size, SDL_GPUDevice * Device, CoSS_UploadGPUInfo * Info, SDL_GPUBuffer * Buffer){
    // Create buffer info objects
    SDL_GPUBufferCreateInfo BufferInfo = {.usage=Info->BufferUsage, .size=Size};
    SDL_GPUTransferBufferCreateInfo TrBufferInfo = {.usage=SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD, .size=Size};

    // Create GPU buffer and transfer buffer
    if (!Buffer){
        Buffer = SDL_CreateGPUBuffer(Device, &BufferInfo);
    }

    SDL_GPUTransferBuffer * TrBuffer = SDL_CreateGPUTransferBuffer(Device, &TrBufferInfo);

    // Map data to a space on the GPU
    void * Map = SDL_MapGPUTransferBuffer(Device, TrBuffer, Info->Cycling);
    memcpy(Map, Data, Size);
    SDL_UnmapGPUTransferBuffer(Device, TrBuffer);

    // Upload data from buffer to the GPU
    SDL_GPUCommandBuffer * Command = SDL_AcquireGPUCommandBuffer(Device);
    SDL_GPUCopyPass * Copy = SDL_BeginGPUCopyPass(Command);
    SDL_GPUBufferRegion BufferRegion = {Buffer, 0, Size};
    SDL_GPUTransferBufferLocation TrBufferLocation = {TrBuffer, 0};
    SDL_UploadToGPUBuffer(Copy, &TrBufferLocation, &BufferRegion, Info->Cycling);
    SDL_EndGPUCopyPass(Copy);
    SDL_SubmitGPUCommandBuffer(Command);
    SDL_ReleaseGPUTransferBuffer(Device, TrBuffer);
    return Buffer;
}


SDL_GPUShader * CoSS_CreateShader(const char * Path, SDL_GPUDevice * Device, SDL_GPUShaderStage ShaderStage){
    size_t ShaderSize;
    void * ShaderData = SDL_LoadFile(Path, &ShaderSize);
    SDL_GPUShaderCreateInfo ShaderInfo = {.code_size=ShaderSize, .code=(const Uint8 *)ShaderData, .entrypoint="main", .format=SDL_GPU_SHADERFORMAT_SPIRV, .stage=ShaderStage};
    SDL_GPUShader * Shader = SDL_CreateGPUShader(Device, &ShaderInfo);
    SDL_free(ShaderData);
    return Shader;
}

void CoSS_TransformPointsToShader(CoSS_Point Point[], int ArraySize, SDL_FRect Viewport){
    for (int i = 0; i < ArraySize; i++){
        Point[i].position[0] = 2*(Point[i].position[0]/Viewport.w)-1;
        // Point[i].position[0] += (Viewport.x/Viewport.w)-1;
        Point[i].position[1] = 2*(Point[i].position[1]/Viewport.h)-1;
        // Point[i].position[1] += (Viewport.y/Viewport.h)-1;
    }
    return;
}

void CoSS_TransformVerticesToShader(CoSS_Vertex Vertices[], int ArraySize, SDL_FRect Viewport){
    for (int i = 0; i < ArraySize; i++){
        Vertices[i].position[0] = 2*(Vertices[i].position[0]/Viewport.w);
        Vertices[i].position[1] = 2*(Vertices[i].position[1]/Viewport.h);
    }
    return;
}
