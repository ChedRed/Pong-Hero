#include "Vector2.h"
#include <SDL3/SDL_gpu.h>
#include <SDL3/SDL_video.h>
#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif
#include "game.cpp"


bool Run = true;
bool Pause = false;
float PauseTimer = 0;
int RenderScale = 2;
bool DynamicScale = true;
bool FullscreenState = false;

SDL_Event e;
SDL_Window * Window;
SDL_GPUDevice * Device;
uint SwapX;
uint SwapY;

std::string Origin = "Left";
Vector2 ViewportSize = Vector2(1000,600);
SDL_FRect WindowRect = {((ViewportSize.x)/2)-(float(544)*RenderScale/2), (ViewportSize.y/2)-(float(260)*RenderScale/2), float(544)*RenderScale, float(260)*RenderScale};
iVector2 TempWindowSize = iVector2(WindowRect.w, WindowRect.h);
Vector2 TempViewportSize = ViewportSize;
SDL_FRect ScreenRect = {0, 0, ViewportSize.x, ViewportSize.y};
const bool * Keystates = SDL_GetKeyboardState(NULL);


int EventCounter = -4;
float EvenTimer = 0;


float Dialation = 1;
float DialTime = 0;
float DeltaTime = 0;
float LasTime = SDL_GetPerformanceCounter();


int main(int argc, char* argv[]){
    SDL_Init(SDL_INIT_VIDEO);
    Window = SDL_CreateWindow("Pong", ViewportSize.x, ViewportSize.y, SDL_WINDOW_RESIZABLE);
    Device = SDL_CreateGPUDevice(SDL_GPU_SHADERFORMAT_SPIRV, false, NULL);
    SDL_ClaimWindowForGPUDevice(Device, Window);
    SDL_SetWindowMinimumSize(Window, WindowRect.w, WindowRect.h+(46*RenderScale));
    // SDL_SetRenderVSync(Render, -1);
    std::cout << "Successfully initialized SDL3 with " << SDL_GetGPUDeviceDriver(Device) << " backend" << std::endl;


    Init(Device, RenderScale, WindowRect, ScreenRect);


    // Create shaders from filepaths
    CoSS_CreateShaderInfo VertShaderInfo = {.ShaderFormat=SDL_GPU_SHADERFORMAT_SPIRV, .ShaderStage=SDL_GPU_SHADERSTAGE_VERTEX};
    CoSS_CreateShaderInfo FragShaderInfo = {.ShaderFormat=SDL_GPU_SHADERFORMAT_SPIRV, .ShaderStage=SDL_GPU_SHADERSTAGE_FRAGMENT};
    SDL_GPUShader * VertShader = CoSS_CreateShader((std::string(SDL_GetBasePath()) + "Resources/Content/Shaders/main.vert.spv").c_str(), Device, SDL_GPU_SHADERSTAGE_VERTEX);
    SDL_GPUShader * FragShader = CoSS_CreateShader((std::string(SDL_GetBasePath()) + "Resources/Content/Shaders/main.frag.spv").c_str(), Device, SDL_GPU_SHADERSTAGE_FRAGMENT);
    std::cout << "Successfully created shaders" << std::endl;


    // Create render pipeline
    SDL_GPUVertexAttribute Attributes[4];
    Attributes[0] = {.location=0, .buffer_slot=0, .format=SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2, .offset=offsetof(CoSS_Vertex, position)};
    Attributes[1] = {.location=1, .buffer_slot=0, .format=SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4, .offset=offsetof(CoSS_Vertex, color)};
    Attributes[2] = {.location=2, .buffer_slot=1, .format=SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2, .offset=offsetof(CoSS_Point, position)};
    Attributes[3] = {.location=3, .buffer_slot=2, .format=SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4, .offset=offsetof(CoSS_Color, color)};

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
    SDL_GPUVertexBufferDescription PipelineVerticesBufferDescription[3];
    PipelineVerticesBufferDescription[0] = {.slot=0, .pitch=sizeof(CoSS_Vertex), .input_rate=SDL_GPU_VERTEXINPUTRATE_VERTEX, .instance_step_rate=0};
    PipelineVerticesBufferDescription[1] = {.slot=1, .pitch=sizeof(CoSS_Point), .input_rate=SDL_GPU_VERTEXINPUTRATE_INSTANCE, .instance_step_rate=1};
    PipelineVerticesBufferDescription[2] = {.slot=2, .pitch=sizeof(CoSS_Color), .input_rate=SDL_GPU_VERTEXINPUTRATE_INSTANCE, .instance_step_rate=1};

    SDL_GPUVertexInputState PipelineVerticesInputState = {.vertex_buffer_descriptions=PipelineVerticesBufferDescription, .num_vertex_buffers=SDL_arraysize(PipelineVerticesBufferDescription), .vertex_attributes=Attributes, .num_vertex_attributes=SDL_arraysize(Attributes)};
    SDL_GPUGraphicsPipelineCreateInfo PipelineInfo = {.vertex_shader=VertShader, .fragment_shader=FragShader, .vertex_input_state=PipelineVerticesInputState, .primitive_type=SDL_GPU_PRIMITIVETYPE_TRIANGLESTRIP, .target_info=PipelineTargetInfo};
    SDL_GPUGraphicsPipeline * Pipeline = SDL_CreateGPUGraphicsPipeline(Device, &PipelineInfo);
    SDL_ReleaseGPUShader(Device, VertShader);
    SDL_ReleaseGPUShader(Device, FragShader);
    std::cout << SDL_GetError() << "Successfully created graphics pipeline" << std::endl;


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
                    ViewportSize = TempWindowSize;
                    Resize(Device, TempViewportSize, ViewportSize, RenderScale, &ScreenRect, &WindowRect);
                    TempViewportSize = ViewportSize;
                    break;

                case SDL_EVENT_KEY_DOWN:
                    if (e.key.key == SDLK_ESCAPE){
                        Pause = !Pause;
                    }
                    else if (e.key.key == SDLK_F11){
                        FullscreenState = !FullscreenState;
                        SDL_SetWindowFullscreen(Window, FullscreenState);
                    }
                    break;
            }
        }

        PauseTimer = fmax(0, fmin(1, PauseTimer + ((Pause*2-1) * DeltaTime * 2)));
        if (PauseTimer > 0){
            Dialation = 1-PauseTimer;
        }

        Update(Device, DialTime, RenderScale, Keystates, WindowRect, ScreenRect);

        // Setup for rendering
        SwapX = ViewportSize.x;
        SwapY = ViewportSize.y;
        SDL_GPUCommandBuffer * Command = SDL_AcquireGPUCommandBuffer(Device);
        SDL_GPUTexture * Swapchain = nullptr;
        SDL_WaitAndAcquireGPUSwapchainTexture(Command, Window, &Swapchain, NULL, NULL);
        SDL_GPUColorTargetInfo Target = {.texture=Swapchain, .clear_color={0.0f, 0.0f, 0.0f, 1.0f}, .load_op=SDL_GPU_LOADOP_CLEAR, .store_op=SDL_GPU_STOREOP_STORE, .cycle=true};
        SDL_GPURenderPass * RenderPass = SDL_BeginGPURenderPass(Command, &Target, 1, NULL);
        SDL_BindGPUGraphicsPipeline(RenderPass, Pipeline);

        Render(Device, Command, RenderPass, ScreenRect);


        // Push to screen
        SDL_EndGPURenderPass(RenderPass);
        SDL_SubmitGPUCommandBuffer(Command);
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
