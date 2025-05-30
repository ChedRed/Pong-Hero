#include "Vector2.h"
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
    Window = SDL_CreateWindow("Pong", ViewportSize.x, ViewportSize.y, SDL_WINDOW_VULKAN);
    Device = SDL_CreateGPUDevice(SDL_GPU_SHADERFORMAT_SPIRV, false, NULL);
    SDL_ClaimWindowForGPUDevice(Device, Window);
    SDL_SetWindowMinimumSize(Window, WindowRect.w, WindowRect.h+(46*RenderScale));
    // SDL_SetRenderVSync(Render, -1);
    std::cout << "Successfully initialized SDL3 with " << SDL_GetGPUDeviceDriver(Device) << " backend" << std::endl;


    std::cout << WindowRect.w << ", " << WindowRect.h << "; " << ViewportSize.x << ", " << ViewportSize.y << std::endl;


    Init(Device, RenderScale, WindowRect, ScreenRect, ViewportSize);


    // Create shaders from filepaths
    CoSS_CreateShaderInfo VertShaderInfo = {.ShaderFormat=SDL_GPU_SHADERFORMAT_SPIRV, .ShaderStage=SDL_GPU_SHADERSTAGE_VERTEX};
    CoSS_CreateShaderInfo FragShaderInfo = {.ShaderFormat=SDL_GPU_SHADERFORMAT_SPIRV, .ShaderStage=SDL_GPU_SHADERSTAGE_FRAGMENT};
    SDL_GPUShader * VertShader = CoSS_CreateShader((std::string(SDL_GetBasePath()) + "Resources/Content/Shaders/main.vert.spv").c_str(), Device, SDL_GPU_SHADERSTAGE_VERTEX);
    SDL_GPUShader * FragShader = CoSS_CreateShader((std::string(SDL_GetBasePath()) + "Resources/Content/Shaders/main.frag.spv").c_str(), Device, SDL_GPU_SHADERSTAGE_FRAGMENT);
    std::cout << "Successfully created shaders" << std::endl;


    // Create render pipeline
    SDL_GPUVertexAttribute Attributes[3];
    Attributes[0] = {.location=0, .buffer_slot=0, .format=SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2, .offset=offsetof(CoSS_Vertex, position)};
    Attributes[1] = {.location=1, .buffer_slot=0, .format=SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4, .offset=offsetof(CoSS_Vertex, color)};
    Attributes[2] = {.location=2, .buffer_slot=1, .format=SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2, .offset=offsetof(CoSS_Point, position)};
    // SDL_GPUColorTargetDescription SwapchainColorTargetDescription[1] = {{.format=SDL_GetGPUSwapchainTextureFormat(Device, Window)}}; // No transparency; transparent windows are unsupported

    SDL_GPUColorTargetDescription ColorTargetDescription[] = {{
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
    SDL_GPUVertexBufferDescription PipelineVerticesBufferDescription[2] = {{.slot=0, .pitch=sizeof(CoSS_Vertex), .input_rate=SDL_GPU_VERTEXINPUTRATE_VERTEX, .instance_step_rate=0}, {.slot=1, .pitch=sizeof(CoSS_Point), .input_rate=SDL_GPU_VERTEXINPUTRATE_INSTANCE, .instance_step_rate=1}};
    SDL_GPUVertexInputState PipelineVerticesInputState = {.vertex_buffer_descriptions=PipelineVerticesBufferDescription, .num_vertex_buffers=SDL_arraysize(PipelineVerticesBufferDescription), .vertex_attributes=Attributes, .num_vertex_attributes=SDL_arraysize(Attributes)};
    SDL_GPUGraphicsPipelineCreateInfo PipelineInfo = {.vertex_shader=VertShader, .fragment_shader=FragShader, .vertex_input_state=PipelineVerticesInputState, .primitive_type=SDL_GPU_PRIMITIVETYPE_TRIANGLESTRIP, .target_info=PipelineTargetInfo}; //.rasterizer_state={.fill_mode=SDL_GPU_FILLMODE_FILL, .cull_mode=SDL_GPU_CULLMODE_BACK, .front_face=SDL_GPU_FRONTFACE_COUNTER_CLOCKWISE} .depth_stencil_state={.enable_depth_test = false, .enable_depth_write = false}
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
                    ScreenRect = {0, 0, ViewportSize.x, ViewportSize.y};
                    WindowRect.x = (ViewportSize.x/2)-(WindowRect.w/2);
                    WindowRect.y = (15*RenderScale)+(ViewportSize.y/2)-(WindowRect.h/2);
                    Left.x = WindowRect.x+(8*RenderScale);
                    Right.x = WindowRect.x+WindowRect.w-(16*RenderScale);
                    LeftPos.x -= (TempViewportSize.y - ViewportSize.y)/2;
                    RightPos.x -= (TempViewportSize.y - ViewportSize.y)/2;
                    for (int i = 0; i < Balls.size(); i++){
                        Balls[i].UpdateWindow((TempViewportSize - ViewportSize)/2);
                    }
                    TempViewportSize = ViewportSize;
                    Score.Position = Vector2(ViewportSize.x/2, WindowRect.y-(23*RenderScale));
                    Menu.Position = Vector2(ViewportSize/2);
                    EvenText.Position = Vector2(ViewportSize.x/2, WindowRect.y-(23*RenderScale));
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

        Tick(DialTime, RenderScale, Keystates, WindowRect);

        // Setup for rendering
        SwapX = ViewportSize.x;
        SwapY = ViewportSize.y;
        SDL_GPUCommandBuffer * Command = SDL_AcquireGPUCommandBuffer(Device);
        SDL_GPUTexture * Swapchain = nullptr;
        SDL_WaitAndAcquireGPUSwapchainTexture(Command, Window, &Swapchain, NULL, NULL);
        SDL_GPUColorTargetInfo Target = {.texture=Swapchain, .clear_color={0.0f, 0.0f, 0.0f, 1.0f}, .load_op=SDL_GPU_LOADOP_CLEAR, .store_op=SDL_GPU_STOREOP_STORE, .cycle=true};
        SDL_GPURenderPass * RenderPass = SDL_BeginGPURenderPass(Command, &Target, 1, NULL);
        SDL_BindGPUGraphicsPipeline(RenderPass, Pipeline);

        SDL_GPUViewport Viewport = {0, ScreenRect.h, ScreenRect.w, -ScreenRect.h};
        SDL_SetGPUViewport(RenderPass, &Viewport);


        Render(Device, RenderPass, ScreenRect);


        // Draw paddles and balls
        // for (int i = 0; i < Balls.size(); i++){
        //     Balls[i].Render(Render);
        // }
        // SDL_SetRenderDrawColorFloat(Render, 1, 1, 1, 1);
        // SDL_RenderFillRect(Render, &Left);
        // SDL_RenderFillRect(Render, &Right);

        // // Draw floor and ceiling
        // SDL_FRect Border;
        // Border = {WindowRect.x, WindowRect.y, WindowRect.w, float(-8*RenderScale)};
        // SDL_RenderFillRect(Render, &Border);
        // Border = {WindowRect.x, WindowRect.y+WindowRect.h, WindowRect.w, float(8*RenderScale)};
        // SDL_RenderFillRect(Render, &Border);

        // // Draw text
        // Score.Render(Render);
        // EvenText.Color.a = EvenTimer*255;
        // EvenText.Render(Render);

        // // Draw pause screen
        // SDL_SetRenderDrawColorFloat(Render, 0, 0, 0, (float)PauseTimer/2);
        // SDL_RenderFillRect(Render, &ScreenRect);
        // Menu.Color.a = PauseTimer*255;
        // Menu.Render(Render);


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
