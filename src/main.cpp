#include "SDL3/SDL_gpu.h"
#include "Vector2.h"
#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif
#include "game.cpp"

std::string _BASEPATH = SDL_GetBasePath();

// #ifdef __APPLE__
// #define SHADERFORMAT SDL_GPU_SHADERFORMAT_MSL
// #define SHADEREXTENSION ".msl"
// #define BASEPATH _BASEPATH
// #elif _WIN32
// #define SHADERFORMAT SDL_GPU_SHADERFORMAT_DXIL
// #define SHADEREXTENSION ".dxil"
// #define BASEPATH _BASEPATH+"Resources"
// #else
#define SHADERFORMAT SDL_GPU_SHADERFORMAT_SPIRV
#define SHADEREXTENSION ".spv"
#define BASEPATH _BASEPATH+"Resources"
// #endif

bool Run = true;
bool Pause = false;
float PauseTimer = 0;
float RenderScale = 2;
bool Windowed = true;

SDL_Event e;
SDL_Window * Window;
SDL_GPUDevice * Device;
SDL_GPUTexture * Swapchain;
SDL_GPUTexture * LastFrame;
SDL_GPUTextureCreateInfo LastFrameInfo;
SDL_GPUTextureCreateInfo CharAtlasInfo;
bool Swap = false;
Uint32 SwapX;
Uint32 SwapY;

std::string Origin = "Left";
Vector2 ViewportSize = Vector2(1000,600);
SDL_FRect WindowRect = {((ViewportSize.x)/2)-272, (ViewportSize.y/2)-111, 544, 260};
iVector2 TempWindowSize = iVector2(WindowRect.w, WindowRect.h);
Vector2 TempViewportSize = ViewportSize;
// SDL_FRect ScreenRect = {0, 0, ViewportSize.x, ViewportSize.y};
const bool * Keystates = SDL_GetKeyboardState(NULL);


std::string Charsheet = "111111000111111110001111110100111111000100111101011111110001111101100010111111110001111111100111000010101000011010010101100000101011111110111100111111111111111111001111111111110001001001010110001101011000111011100111111111111111111111110000010011110010001000011111111111101000111000001100000000111111111111111111111101100000010101010000000110101010101010111111111110110100000111111111111110101010000010100011100000110101111111000011111111101111100000111110111011111111000111010001100010001000100100011011101110111111111100000111111111111011111010000000100101000010010101100011111111100110111011001110";
std::string CharTable = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789:|()";
iVector2 CharDimensions = iVector2(3, 5);
iVector2 CharTableDimensions = iVector2(24, 25);
Uint32 CharData[600];


int EventCounter = -4;
float EvenTimer = 0;


float Dialation = 1;
float DialTime = 0;
float DeltaTime = 0;
float LasTime = SDL_GetPerformanceCounter();


int main(int argc, char* argv[]){
    SDL_Init(SDL_INIT_VIDEO);
    Window = SDL_CreateWindow("Pong", ViewportSize.x, ViewportSize.y, SDL_WINDOW_RESIZABLE);
    Device = SDL_CreateGPUDevice(SHADERFORMAT, false, NULL);
    SDL_ClaimWindowForGPUDevice(Device, Window);
    SDL_SetWindowMinimumSize(Window, WindowRect.w * RenderScale, (WindowRect.h+46) * RenderScale);
    // SDL_SetRenderVSync(Render, -1);
    // SDL_SetWindowSurfaceVSync(Window, 1);
    std::cout << "Successfully initialized SDL3 with " << SDL_GetGPUDeviceDriver(Device) << " backend" << std::endl;


    Init(Device, WindowRect, ViewportSize, RenderScale);


    // Create render/sampler texture
    LastFrameInfo = {
        .type = SDL_GPU_TEXTURETYPE_2D,
        .format = SDL_GetGPUSwapchainTextureFormat(Device, Window),
        .usage = SDL_GPU_TEXTUREUSAGE_SAMPLER | SDL_GPU_TEXTUREUSAGE_COLOR_TARGET,
        .width = (Uint32)ViewportSize.x,
        .height = (Uint32)ViewportSize.y,
        .layer_count_or_depth = 1,
        .num_levels = 1,
        .sample_count = SDL_GPU_SAMPLECOUNT_1,
    };
    LastFrame = SDL_CreateGPUTexture(Device, &LastFrameInfo);



    // Create shaders from filepaths
    CoSS_CreateShaderInfo VertDefaultShaderInfo = {.UniformCount=1, .ShaderFormat=SHADERFORMAT, .ShaderStage=SDL_GPU_SHADERSTAGE_VERTEX};
    CoSS_CreateShaderInfo FragDefaultShaderInfo = {.UniformCount=0, .ShaderFormat=SHADERFORMAT, .ShaderStage=SDL_GPU_SHADERSTAGE_FRAGMENT};
    SDL_GPUShader * VertDefaultShader = CoSS_CreateShader((std::string(SDL_GetBasePath()) + "Content/Shaders/default.vert" + SHADEREXTENSION).c_str(), Device, &VertDefaultShaderInfo);
    SDL_GPUShader * FragDefaultShader = CoSS_CreateShader((std::string(SDL_GetBasePath()) + "Content/Shaders/default.frag" + SHADEREXTENSION).c_str(), Device, &FragDefaultShaderInfo);

    CoSS_CreateShaderInfo VertSceneShaderInfo = {.UniformCount=1, .ShaderFormat=SHADERFORMAT, .ShaderStage=SDL_GPU_SHADERSTAGE_VERTEX};
    CoSS_CreateShaderInfo FragSceneShaderInfo = {.UniformCount=1, .ShaderFormat=SHADERFORMAT, .ShaderStage=SDL_GPU_SHADERSTAGE_FRAGMENT};
    SDL_GPUShader * VertSceneShader = CoSS_CreateShader((std::string(SDL_GetBasePath()) + "Content/Shaders/scene.vert" + SHADEREXTENSION).c_str(), Device, &VertSceneShaderInfo);
    SDL_GPUShader * FragSceneShader = CoSS_CreateShader((std::string(SDL_GetBasePath()) + "Content/Shaders/scene.frag" + SHADEREXTENSION).c_str(), Device, &FragSceneShaderInfo);

    CoSS_CreateShaderInfo VertTrailShaderInfo = {.UniformCount=1, .ShaderFormat=SHADERFORMAT, .ShaderStage=SDL_GPU_SHADERSTAGE_VERTEX};
    CoSS_CreateShaderInfo FragTrailShaderInfo = {.UniformCount=1, .ShaderFormat=SHADERFORMAT, .ShaderStage=SDL_GPU_SHADERSTAGE_FRAGMENT};
    SDL_GPUShader * VertTrailShader = CoSS_CreateShader((std::string(SDL_GetBasePath()) + "Content/Shaders/trail.vert" + SHADEREXTENSION).c_str(), Device, &VertTrailShaderInfo);
    SDL_GPUShader * FragTrailShader = CoSS_CreateShader((std::string(SDL_GetBasePath()) + "Content/Shaders/trail.frag" + SHADEREXTENSION).c_str(), Device, &FragTrailShaderInfo);

    CoSS_CreateShaderInfo VertUIShaderInfo = {.UniformCount=1, .ShaderFormat=SHADERFORMAT, .ShaderStage=SDL_GPU_SHADERSTAGE_VERTEX};
    CoSS_CreateShaderInfo FragUIShaderInfo = {.UniformCount=1, .ShaderFormat=SHADERFORMAT, .ShaderStage=SDL_GPU_SHADERSTAGE_FRAGMENT};
    SDL_GPUShader * VertUIShader = CoSS_CreateShader((std::string(SDL_GetBasePath()) + "Content/Shaders/ui.vert" + SHADEREXTENSION).c_str(), Device, &VertUIShaderInfo);
    SDL_GPUShader * FragUIShader = CoSS_CreateShader((std::string(SDL_GetBasePath()) + "Content/Shaders/ui.frag" + SHADEREXTENSION).c_str(), Device, &FragUIShaderInfo);
    std::cout << SDL_GetError() << "Successfully created shaders" << std::endl;


    // Create render pipeline
    SDL_GPUColorTargetDescription ColorTargetDescription[1] = {{
        .format = SDL_GetGPUSwapchainTextureFormat(Device, Window),
        .blend_state = {
            .src_color_blendfactor = SDL_GPU_BLENDFACTOR_SRC_ALPHA,
            .dst_color_blendfactor = SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA,
            .color_blend_op = SDL_GPU_BLENDOP_ADD,
            .src_alpha_blendfactor = SDL_GPU_BLENDFACTOR_SRC_ALPHA,
            .dst_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA,
            .alpha_blend_op = SDL_GPU_BLENDOP_ADD,
            .enable_blend = true,
        }}
    };
    SDL_GPUGraphicsPipelineTargetInfo PipelineTargetInfo = {.color_target_descriptions=ColorTargetDescription, .num_color_targets=1};

    SDL_GPUVertexAttribute DefaultAttributes[4];
    DefaultAttributes[0] = {.location=0, .buffer_slot=0, .format=SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2, .offset=offsetof(CoSS_Vertex, position)};
    DefaultAttributes[1] = {.location=1, .buffer_slot=0, .format=SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4, .offset=offsetof(CoSS_Vertex, color)};
    DefaultAttributes[2] = {.location=2, .buffer_slot=1, .format=SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2, .offset=offsetof(CoSS_Point, position)};
    DefaultAttributes[3] = {.location=3, .buffer_slot=2, .format=SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4, .offset=offsetof(CoSS_Color, color)};

    SDL_GPUVertexAttribute TrailAttributes[4];
    TrailAttributes[0] = {.location=0, .buffer_slot=0, .format=SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2, .offset=offsetof(CoSS_Vertex, position)};
    TrailAttributes[1] = {.location=1, .buffer_slot=0, .format=SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4, .offset=offsetof(CoSS_Vertex, color)};
    TrailAttributes[2] = {.location=2, .buffer_slot=1, .format=SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2, .offset=offsetof(CoSS_Point, position)};
    TrailAttributes[3] = {.location=3, .buffer_slot=2, .format=SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4, .offset=offsetof(CoSS_Color, color)};

    SDL_GPUVertexAttribute SceneAttributes[2];
    SceneAttributes[0] = {.location=0, .buffer_slot=0, .format=SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2, .offset=offsetof(CoSS_Point, position)};
    SceneAttributes[1] = {.location=1, .buffer_slot=1, .format=SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2, .offset=offsetof(CoSS_Point, position)};

    SDL_GPUVertexAttribute UIAttributes[2];
    UIAttributes[0] = {.location=0, .buffer_slot=0, .format=SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2, .offset=offsetof(CoSS_Point, position)};
    UIAttributes[1] = {.location=1, .buffer_slot=1, .format=SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2, .offset=offsetof(CoSS_Point, position)};


    SDL_GPUVertexBufferDescription DefaultPipelineVerticesBufferDescription[3];
    DefaultPipelineVerticesBufferDescription[0] = {.slot=0, .pitch=sizeof(CoSS_Vertex), .input_rate=SDL_GPU_VERTEXINPUTRATE_VERTEX, .instance_step_rate=0};
    DefaultPipelineVerticesBufferDescription[1] = {.slot=1, .pitch=sizeof(CoSS_Point), .input_rate=SDL_GPU_VERTEXINPUTRATE_INSTANCE, .instance_step_rate=1};
    DefaultPipelineVerticesBufferDescription[2] = {.slot=2, .pitch=sizeof(CoSS_Color), .input_rate=SDL_GPU_VERTEXINPUTRATE_INSTANCE, .instance_step_rate=1};

    SDL_GPUVertexBufferDescription TrailPipelineVerticesBufferDescription[3];
    TrailPipelineVerticesBufferDescription[0] = {.slot=0, .pitch=sizeof(CoSS_Vertex), .input_rate=SDL_GPU_VERTEXINPUTRATE_VERTEX, .instance_step_rate=0};
    TrailPipelineVerticesBufferDescription[1] = {.slot=1, .pitch=sizeof(CoSS_Point), .input_rate=SDL_GPU_VERTEXINPUTRATE_INSTANCE, .instance_step_rate=1};
    TrailPipelineVerticesBufferDescription[2] = {.slot=2, .pitch=sizeof(CoSS_Color), .input_rate=SDL_GPU_VERTEXINPUTRATE_INSTANCE, .instance_step_rate=1};

    SDL_GPUVertexBufferDescription ScenePipelineVerticesBufferDescription[2];
    ScenePipelineVerticesBufferDescription[0] = {.slot=0, .pitch=sizeof(CoSS_Point), .input_rate=SDL_GPU_VERTEXINPUTRATE_VERTEX, .instance_step_rate=0};
    ScenePipelineVerticesBufferDescription[1] = {.slot=1, .pitch=sizeof(CoSS_Point), .input_rate=SDL_GPU_VERTEXINPUTRATE_VERTEX, .instance_step_rate=0};

    SDL_GPUVertexBufferDescription UIPipelineVerticesBufferDescription[2];
    UIPipelineVerticesBufferDescription[0] = {.slot=0, .pitch=sizeof(CoSS_Point), .input_rate=SDL_GPU_VERTEXINPUTRATE_VERTEX, .instance_step_rate=0};
    UIPipelineVerticesBufferDescription[1] = {.slot=1, .pitch=sizeof(CoSS_Point), .input_rate=SDL_GPU_VERTEXINPUTRATE_VERTEX, .instance_step_rate=0};



    CoSS_CreatePipelineInfo DefaultPipelineInfo = {.VertexBufferDescription=DefaultPipelineVerticesBufferDescription, .VertexBufferSize=SDL_arraysize(DefaultPipelineVerticesBufferDescription), .VertexAttributes=DefaultAttributes, .VertexAttributeSize=SDL_arraysize(DefaultAttributes), .VertexShader=VertDefaultShader, .FragmentShader=FragDefaultShader, .PrimitiveType=SDL_GPU_PRIMITIVETYPE_TRIANGLESTRIP, .PipelineTarget=PipelineTargetInfo};
    SDL_GPUGraphicsPipeline * DefaultPipeline = CoSS_CreatePipeline(Device, &DefaultPipelineInfo);
    std::cout << SDL_GetError() << std::endl;
    CoSS_CreatePipelineInfo TrailPipelineInfo = {.VertexBufferDescription=TrailPipelineVerticesBufferDescription, .VertexBufferSize=SDL_arraysize(TrailPipelineVerticesBufferDescription), .VertexAttributes=TrailAttributes, .VertexAttributeSize=SDL_arraysize(TrailAttributes), .VertexShader=VertTrailShader, .FragmentShader=FragTrailShader, .PrimitiveType=SDL_GPU_PRIMITIVETYPE_TRIANGLESTRIP, .PipelineTarget=PipelineTargetInfo};
    SDL_GPUGraphicsPipeline * TrailPipeline = CoSS_CreatePipeline(Device, &TrailPipelineInfo);
    std::cout << SDL_GetError() << std::endl;
    CoSS_CreatePipelineInfo ScenePipelineInfo = {.VertexBufferDescription=ScenePipelineVerticesBufferDescription, .VertexBufferSize=SDL_arraysize(ScenePipelineVerticesBufferDescription), .VertexAttributes=SceneAttributes, .VertexAttributeSize=SDL_arraysize(SceneAttributes), .VertexShader=VertSceneShader, .FragmentShader=FragSceneShader, .PrimitiveType=SDL_GPU_PRIMITIVETYPE_TRIANGLESTRIP, .PipelineTarget=PipelineTargetInfo};
    SDL_GPUGraphicsPipeline * ScenePipeline = CoSS_CreatePipeline(Device, &ScenePipelineInfo);
    std::cout << SDL_GetError() << std::endl;
    CoSS_CreatePipelineInfo UIPipelineInfo = {.VertexBufferDescription=UIPipelineVerticesBufferDescription, .VertexBufferSize=SDL_arraysize(UIPipelineVerticesBufferDescription), .VertexAttributes=UIAttributes, .VertexAttributeSize=SDL_arraysize(UIAttributes), .VertexShader=VertUIShader, .FragmentShader=FragUIShader, .PrimitiveType=SDL_GPU_PRIMITIVETYPE_TRIANGLESTRIP, .PipelineTarget=PipelineTargetInfo};
    SDL_GPUGraphicsPipeline * UIPipeline = CoSS_CreatePipeline(Device, &UIPipelineInfo);
    std::cout << SDL_GetError() << std::endl;

    SDL_ReleaseGPUShader(Device, VertDefaultShader);
    SDL_ReleaseGPUShader(Device, FragDefaultShader);
    SDL_ReleaseGPUShader(Device, VertTrailShader);
    SDL_ReleaseGPUShader(Device, FragTrailShader);
    SDL_ReleaseGPUShader(Device, VertSceneShader);
    SDL_ReleaseGPUShader(Device, FragSceneShader);
    SDL_ReleaseGPUShader(Device, VertUIShader);
    SDL_ReleaseGPUShader(Device, FragUIShader);
    std::cout << SDL_GetError() <<  "Successfully created graphics pipeline" << std::endl;

    // Create character atlas
    CharAtlasInfo = {
        .type = SDL_GPU_TEXTURETYPE_2D,
        .format = SDL_GetGPUSwapchainTextureFormat(Device, Window),
        .usage = SDL_GPU_TEXTUREUSAGE_SAMPLER | SDL_GPU_TEXTUREUSAGE_COLOR_TARGET,
        .width = (Uint32)CharTableDimensions.x,
        .height = (Uint32)CharTableDimensions.y,
        .layer_count_or_depth = 1,
        .num_levels = 1,
        .sample_count = SDL_GPU_SAMPLECOUNT_1,
    };

    for (int y = 0; y < CharTableDimensions.y; y++){
        for (int x = 0; x < CharTableDimensions.x; x++){
            int index = x+(y*CharTableDimensions.x);
            if (Charsheet[index] == '1'){
                CharData[index] = (255<<24)|(255<<16)|(255<<8)|255;
            }
            else{
                CharData[index] = (0<<24)|(0<<16)|(0<<8)|0;
            }
        }
    }


    CoSS_UploadGPUTextureInfo CharInfo = {.TextureInfo=&CharAtlasInfo, .Cycling=true};
    SDL_GPUTexture * CharAtlas = CoSS_UploadGPUTexture(&CharData, sizeof(CharData), Device, &CharInfo);

    // Create sampler
    SDL_GPUSamplerCreateInfo SamplerInfo = {
        .min_filter = SDL_GPU_FILTER_NEAREST,
        .mag_filter = SDL_GPU_FILTER_NEAREST,
        .mipmap_mode = SDL_GPU_SAMPLERMIPMAPMODE_NEAREST,
        .address_mode_u = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE,
        .address_mode_v = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE,
        .address_mode_w = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE,
    };
    SDL_GPUSampler * Sampler = SDL_CreateGPUSampler(Device, &SamplerInfo);
    std::cout << "Successfully created sampler" << std::endl;



    while (Run){
        DeltaTime = ((SDL_GetPerformanceCounter() - LasTime) / SDL_GetPerformanceFrequency());
        DialTime = DeltaTime * Dialation;
        LasTime = SDL_GetPerformanceCounter();


        while (SDL_PollEvent(&e)) {
            switch (e.type) {
                case SDL_EVENT_QUIT:
                    Run = false;
                    break;

                case SDL_EVENT_WINDOW_RESIZED:
                    SDL_GetWindowSize(Window, &TempWindowSize.x, &TempWindowSize.y);
                    SDL_ReleaseGPUTexture(Device, LastFrame);
                    LastFrameInfo.width = (Uint32)ViewportSize.x;
                    LastFrameInfo.width = (Uint32)ViewportSize.y;
                    LastFrame = SDL_CreateGPUTexture(Device, &LastFrameInfo);
                    ViewportSize = TempWindowSize;
                    ViewportSize.y = int(ViewportSize.y/2)*2;
                    Resize(Device, TempViewportSize, ViewportSize, &WindowRect, &RenderScale);
                    TempViewportSize = ViewportSize;
                    break;

                case SDL_EVENT_KEY_DOWN:
                    if (e.key.key == SDLK_ESCAPE){
                        Pause = !Pause;
                    }
                    else if (e.key.key == SDLK_F11){
                        SDL_SetWindowFullscreen(Window, Windowed);
                    }
                    break;

                case SDL_EVENT_WINDOW_ENTER_FULLSCREEN:
                    Windowed = false;
                    break;

                case SDL_EVENT_WINDOW_LEAVE_FULLSCREEN:
                    Windowed = true;
                    break;
            }
        }



        PauseTimer = fmax(0, fmin(1, PauseTimer + ((Pause*2-1) * DeltaTime * 2)));
        if (PauseTimer > 0){
            Dialation = 1-PauseTimer;
        }



        Update(Device, DialTime, Keystates, WindowRect);



        // Setup for rendering
        SwapX = ViewportSize.x;
        SwapY = ViewportSize.y;
        SDL_GPUCommandBuffer * Command = SDL_AcquireGPUCommandBuffer(Device);
        SDL_WaitAndAcquireGPUSwapchainTexture(Command, Window, &Swapchain, &SwapX, &SwapY);
        SDL_GPUColorTargetInfo RenderTarget = {.texture=Swapchain, .clear_color={0.0f, 0.0f, 0.0f, 1.0f}, .load_op=SDL_GPU_LOADOP_CLEAR, .store_op=SDL_GPU_STOREOP_STORE, .cycle=true};
        SDL_GPURenderPass * RenderPass = SDL_BeginGPURenderPass(Command, &RenderTarget, 1, NULL);


        SDL_BindGPUGraphicsPipeline(RenderPass, ScenePipeline);
        RenderInternalScene(Command, RenderPass, LastFrame, RenderScale);


        SDL_BindGPUGraphicsPipeline(RenderPass, DefaultPipeline);
        RenderObjects(Device, Command, RenderPass, RenderScale);


        SDL_BindGPUGraphicsPipeline(RenderPass, UIPipeline);
        RenderUI(Command, RenderPass, Sampler, CharAtlas, RenderScale);

        // Push to screen
        SDL_EndGPURenderPass(RenderPass);
        SDL_SubmitGPUCommandBuffer(Command);



        // Copy current frame to previous frame texture
        SDL_GPUCopyPass * CopyPass = SDL_BeginGPUCopyPass(Command);
        SDL_GPUTextureLocation SwapchainLocation = {.texture=Swapchain, .mip_level=0, .layer=0, .x=0, .y=0, .z=0};
        SDL_GPUTextureLocation LastFrameLocation = {.texture=LastFrame, .mip_level=0, .layer=0, .x=0, .y=0, .z=0};
        SDL_CopyGPUTextureToTexture(CopyPass, &SwapchainLocation, &LastFrameLocation, SwapX, SwapY, 1, false);
        SDL_EndGPUCopyPass(CopyPass);
    }

    SDL_DestroyGPUDevice(Device);
    SDL_DestroyWindow(Window);
    SDL_Quit();
    return 0;
}


#ifdef _WIN32
/* Windows window subsystem :( */
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow){
    return main(__argc, __argv);
}
#endif
