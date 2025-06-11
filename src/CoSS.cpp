#include "CoSS.h"


SDL_GPUBuffer * CoSS_UploadGPU(void * Data, Uint32 Size, SDL_GPUDevice * Device, CoSS_UploadGPUInfo * Info, SDL_GPUBuffer * Buffer){

    // Create GPU buffer if necessary
    if (!Buffer){
        SDL_GPUBufferCreateInfo BufferInfo = {.usage=Info->BufferUsage, .size=Size};
        Buffer = SDL_CreateGPUBuffer(Device, &BufferInfo);
    }

    // Create GPU transfer buffer
    SDL_GPUTransferBufferCreateInfo TrBufferInfo = {.usage=SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD, .size=Size};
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


SDL_GPUShader * CoSS_CreateShader(const char * Path, SDL_GPUDevice * Device, CoSS_CreateShaderInfo CoSShaderInfo){
    size_t ShaderSize;
    void * ShaderData = SDL_LoadFile(Path, &ShaderSize);
    SDL_GPUShaderCreateInfo ShaderInfo = {.code_size=ShaderSize, .code=(const Uint8 *)ShaderData, .entrypoint="main", .format=CoSShaderInfo.ShaderFormat, .stage=CoSShaderInfo.ShaderStage, .num_uniform_buffers=CoSShaderInfo.UniformCount};
    SDL_GPUShader * Shader = SDL_CreateGPUShader(Device, &ShaderInfo);
    SDL_free(ShaderData);
    return Shader;
}
