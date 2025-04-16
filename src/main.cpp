#include "Vector2.h"
#include <iostream>
#include <string>
#ifdef _WIN32
#include <windows.h>
#endif
#include "MoreMaths.h"
#include "ball.h"
// #include "CoSS.h"


float FunnyTimer = 5;


bool Run = true;
bool Pause = false;
float PauseTimer = 0;
int RenderScale = 2;
bool DynamicScale = true;
bool FullscreenState = false;

SDL_Event e;
SDL_Window * Window;
SDL_Renderer * Render;
uint SwapX;
uint SwapY;

std::string Origin = "Left";
Vector2 ViewportSize = Vector2(1000,600);
SDL_FRect WindowRect = {((ViewportSize.x)/2)-(float(544)*RenderScale/2), (ViewportSize.y/2)-(float(260)*RenderScale/2), float(544)*RenderScale, float(260)*RenderScale};
iVector2 TempWindowSize = iVector2(WindowRect.w, WindowRect.h);
Vector2 TempViewportSize = ViewportSize;
SDL_FRect ScreenRect = {0, 0, ViewportSize.x, ViewportSize.y};
const bool * Keystates = SDL_GetKeyboardState(NULL);


iVector2 Scores = iVector2(0, 0);
float PaddleHeight = 64*RenderScale;
float MaxBallSpeed = 1024*RenderScale;
SDL_FRect Left = {WindowRect.x+(8*RenderScale), WindowRect.y+(WindowRect.h/2)-(PaddleHeight/2), (float)8*RenderScale, PaddleHeight};
SDL_FRect Right = {WindowRect.x+WindowRect.w-(16*RenderScale), WindowRect.y+(WindowRect.h/2)-(PaddleHeight/2), (float)8*RenderScale, PaddleHeight};
Vector2 LeftPos = Vector2(WindowRect.y+(WindowRect.h/2)-(PaddleHeight/2), 0);
Vector2 RightPos = Vector2(WindowRect.y+(WindowRect.h/2)-(PaddleHeight/2), 0);


int EventCounter = -4;
float EvenTimer = 0;


float Dialation = 1;
float DialTime = 0;
float DeltaTime = 0;
float LasTime = SDL_GetPerformanceCounter();


void UpdateBalls(std::vector<Ball> * Balls, float DialTime, int RenderScale, SDL_FRect WindowRect, SDL_FRect Left, SDL_FRect Right, Vector2 LeftPos, Vector2 RightPos, SimpleText * Score, iVector2 * Scores){
    int Erased = 0;
    iVector2 Side;
    for (int i = 0; i < (*Balls).size(); i++){
        if ((*Balls)[i-Erased].Dead && (*Balls)[i-Erased].Fade == 3){
            (*Balls).erase((*Balls).begin() + i - Erased);
            Erased++;
        }
        else {
            (*Balls)[i-Erased].Update(DialTime, RenderScale, WindowRect, Left, Right, LeftPos, RightPos, Score, Scores);
            if ((*Balls)[i-Erased].Position.x < (WindowRect.x+(WindowRect.w/2))){
                Side.x++;
            }
            else {
                Side.y++;
            }
        }
    }
    if (FunnyTimer > 5){ // (*Balls).size() == 0 &&
        FunnyTimer = 0;
        Balls->push_back(Ball(Vector2(WindowRect.x+(WindowRect.w/2)-((float)4*RenderScale), WindowRect.y+(WindowRect.h/2)-((float)4*RenderScale)), Vector2(((256*(Side.x<Side.y))-128)*RenderScale, 128*RenderScale), {0, 0, (float)8*RenderScale, (float)8*RenderScale}, MaxBallSpeed));
        if ((*Balls).size() > 10000){
            Balls->pop_back();
        }
    }
}


int main(int argc, char* argv[]){
    SDL_Init(SDL_INIT_VIDEO);
    SDL_SetHint(SDL_HINT_RENDER_DRIVER, "vulkan,metal,direct3d,opengl,software");
    Window = SDL_CreateWindow("Pong", ViewportSize.x, ViewportSize.y, SDL_WINDOW_RESIZABLE);
    Render = SDL_CreateRenderer(Window, NULL);
    // Device = SDL_CreateGPUDevice(SDL_GPU_SHADERFORMAT_SPIRV, false, NULL);
    // SDL_ClaimWindowForGPUDevice(Device, Window);
    SDL_SetRenderDrawBlendMode(Render, SDL_BLENDMODE_BLEND);
    SDL_SetWindowMinimumSize(Window, WindowRect.w, WindowRect.h+(46*RenderScale));
    // SDL_SetRenderVSync(Render, -1);
    // std::cout << "Successfully initialized SDL3 with " << SDL_GetGPUDeviceDriver(Device) << " backend" << std::endl;
    std::cout << "Successfully initialized SDL3 with " << SDL_GetRendererName(Render) << " backend" << std::endl;


    SimpleText Score = SimpleText("0:0", Vector2(ViewportSize.x/2, WindowRect.y-(23*RenderScale)), 15*RenderScale, SDL_Color(255, 255, 255, 255));
    SimpleText Menu = SimpleText("PAUSED", Vector2(ViewportSize/2), 24*RenderScale, SDL_Color(255, 255, 255, 0));
    SimpleText EvenText = SimpleText("NONE", Vector2(ViewportSize.x/2, WindowRect.y-(23*RenderScale)), 15*RenderScale, SDL_Color(255, 255, 255, 255));

    std::vector<Ball> Balls;

    // Create paddle vertices and instance data
    // CoSS_Vertex PaddleVertices[4] = {{0, 0, 1, 1, 1, 1}, {(float)8*RenderScale, 0, 1, 1, 1, 1}, {0, PaddleHeight, 1, 1, 1, 1}, {(float)8*RenderScale, PaddleHeight, 1, 1, 1, 1}};
    // CoSS_Vertex PaddleVertices[3] = {{{-0.5f, 0.0f}, {1.0f, 1.0f, 1.0f, 1.0f}}, {{0.5f, 0.0f}, {1.0f, 1.0f, 1.0f, 1.0f}}, {{0.0f, 1.0f}, {1.0f, 1.0f, 1.0f, 1.0f}}};
    // CoSS_Point PaddleInstances[2] = {{Left.x, Left.y}, {Right.x, Right.y}};
    // CoSS_Point PaddleInstances[2] = {{0.0f, 0.0f}, {0.0f, 0.0f}};


    // Upload data to GPU
    // CoSS_UploadGPUInfo PaddleVerticesInfo = {.BufferUsage = SDL_GPU_BUFFERUSAGE_VERTEX, .Cycling=false};
    // CoSS_UploadGPUInfo PaddleInstancesInfo = {.BufferUsage = SDL_GPU_BUFFERUSAGE_VERTEX, .Cycling=true};
    // SDL_GPUBuffer * PaddleVerticesBuffer = CoSS_UploadGPU(PaddleVertices, sizeof(PaddleVertices), Device, &PaddleVerticesInfo);
    // SDL_GPUBuffer * PaddleInstancesBuffer = CoSS_UploadGPU(PaddleInstances, sizeof(PaddleInstances), Device, &PaddleInstancesInfo);
    // std::cout << "Successfully uploaded vertices and instance data" << std::endl;


    // Create shaders from filepaths
    // CoSS_CreateShaderInfo VertShaderInfo = {.ShaderFormat=SDL_GPU_SHADERFORMAT_SPIRV, .ShaderStage=SDL_GPU_SHADERSTAGE_VERTEX};
    // CoSS_CreateShaderInfo FragShaderInfo = {.ShaderFormat=SDL_GPU_SHADERFORMAT_SPIRV, .ShaderStage=SDL_GPU_SHADERSTAGE_FRAGMENT};
    // SDL_GPUShader * VertShader = CoSS_CreateShader((std::string(SDL_GetBasePath()) + "Resources/Content/Shaders/main.vert.spv").c_str(), Device, SDL_GPU_SHADERSTAGE_VERTEX);
    // SDL_GPUShader * FragShader = CoSS_CreateShader((std::string(SDL_GetBasePath()) + "Resources/Content/Shaders/main.frag.spv").c_str(), Device, SDL_GPU_SHADERSTAGE_FRAGMENT);
    // SDL_Delay(1000);
    // std::cout << "Successfully created shaders" << std::endl;


    // Create render pipeline
    // SDL_GPUVertexAttribute Attributes[3];
    // Attributes[0] = {.location=0, .buffer_slot=0, .format=SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2, .offset=offsetof(CoSS_Vertex, position)};
    // Attributes[1] = {.location=1, .buffer_slot=0, .format=SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4, .offset=offsetof(CoSS_Vertex, color)};
    // Attributes[2] = {.location=2, .buffer_slot=1, .format=SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2, .offset=offsetof(CoSS_Point, position)};
    // SDL_GPUVertexBufferDescription PaddleVerticesBufferDescription[2] = {{.slot=0, .pitch=sizeof(CoSS_Vertex), .input_rate=SDL_GPU_VERTEXINPUTRATE_VERTEX, .instance_step_rate=0}, {.slot=1, .pitch=sizeof(CoSS_Point), .input_rate=SDL_GPU_VERTEXINPUTRATE_INSTANCE, .instance_step_rate=1}};
    // SDL_GPUVertexInputState PaddleVerticesInputState = {.vertex_buffer_descriptions=PaddleVerticesBufferDescription, .num_vertex_buffers=SDL_arraysize(PaddleVerticesBufferDescription), .vertex_attributes=Attributes, .num_vertex_attributes=SDL_arraysize(Attributes)};
    // SDL_GPUGraphicsPipelineCreateInfo PipelineInfo = {.vertex_shader=VertShader, .fragment_shader=FragShader, .vertex_input_state=PaddleVerticesInputState, .primitive_type=SDL_GPU_PRIMITIVETYPE_TRIANGLELIST, .rasterizer_state={.fill_mode=SDL_GPU_FILLMODE_FILL, .cull_mode=SDL_GPU_CULLMODE_BACK, .front_face=SDL_GPU_FRONTFACE_COUNTER_CLOCKWISE}, .depth_stencil_state={.enable_depth_test = false, .enable_depth_write = false}};
    // SDL_GPUGraphicsPipeline * Pipeline = SDL_CreateGPUGraphicsPipeline(Device, &PipelineInfo);
    // std::cout << SDL_GetError() << "Successfully created graphics pipeline" << std::endl;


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


        if (Keystates[SDL_SCANCODE_W]){
            LeftPos.y -= 2048 * DialTime;
        }
        if (Keystates[SDL_SCANCODE_S]){
            LeftPos.y += 2048 * DialTime;
        }
        if (Keystates[SDL_SCANCODE_I]){
            RightPos.y -= 2048 * DialTime;
        }
        if (Keystates[SDL_SCANCODE_K]){
            RightPos.y += 2048 * DialTime;
        }
        if (!Keystates[SDL_SCANCODE_W] && !Keystates[SDL_SCANCODE_S]){
            LeftPos.y = sign(LeftPos.y) * fmax(0, fabs(LeftPos.y) - (1440 * DialTime));
        }
        if (!Keystates[SDL_SCANCODE_I] && !Keystates[SDL_SCANCODE_K]){
            RightPos.y = sign(RightPos.y) * fmax(0, fabs(RightPos.y) - (1440 * DialTime));
        }


        LeftPos.y = fmax(-192, fmin(192, LeftPos.y));
        RightPos.y = fmax(-192, fmin(192, RightPos.y));


        // Update paddles
        LeftPos.x += LeftPos.y * DialTime * RenderScale;
        RightPos.x += RightPos.y * DialTime * RenderScale;
        if (LeftPos.x < WindowRect.y){
            LeftPos.x = WindowRect.y;
            LeftPos.y = 0;
        }
        else if (LeftPos.x + Left.h - WindowRect.y > WindowRect.h){
            LeftPos.x = WindowRect.h - Left.h + WindowRect.y;
            LeftPos.y = 0;
        }
        if (RightPos.x < WindowRect.y){
            RightPos.x = WindowRect.y;
            RightPos.y = 0;
        }
        else if (RightPos.x + Right.h - WindowRect.y > WindowRect.h){
            RightPos.x = WindowRect.h - Right.h + WindowRect.y;
            RightPos.y = 0;
        }
        Left.y = LeftPos.x;
        Right.y = RightPos.x;


        // Update balls
        //     if (Balls.size() == 0 && FunnyTimer > 1){
        //         FunnyTimer = 1;
        //         Balls.push_back(Ball(Vector2(WindowRect.x+(WindowRect.w/2)-((float)4*RenderScale), WindowRect.y+(WindowRect.h/2)-((float)4*RenderScale)), Vector2(128*RenderScale, 128*RenderScale), {0, 0, (float)8*RenderScale, (float)8*RenderScale}, MaxBallSpeed));
        //         if (Balls.size() > 10000){
        //             Balls.pop_back();
        //         }
        //     }
        //     int Erased = 0;
        //     for (int i = 0; i < Balls.size(); i++){
        //         if (Balls[i-Erased].Dead && Balls[i-Erased].Fade == 3){
        //             Balls.erase(Balls.begin() + i - Erased);
        //             Erased++;
        //         }
        //         else {
        //             Balls[i-Erased].Update(DialTime, RenderScale, WindowRect, Left, Right, LeftPos, RightPos, &Score, &Scores);
        //         }
        //     }
        UpdateBalls(&Balls, DialTime, RenderScale, WindowRect, Left, Right, LeftPos, RightPos, &Score, &Scores);
        FunnyTimer += DialTime;


        // Setup for rendering
        // SwapX = ViewportSize.x;
        // SwapY = ViewportSize.y;
        SDL_SetRenderDrawColor(Render, 0, 0, 0, 255);
        SDL_RenderClear(Render);
        // SDL_GPUCommandBuffer * Command = SDL_AcquireGPUCommandBuffer(Device);
        // SDL_GPUTexture * Swapchain = nullptr;
        // SDL_WaitAndAcquireGPUSwapchainTexture(Command, Window, &Swapchain, NULL, NULL);
        // SDL_GPUColorTargetInfo Target = {.texture=Swapchain, .clear_color={0.0f, 0.0f, 0.0f, 1.0f}, .load_op=SDL_GPU_LOADOP_CLEAR, .store_op=SDL_GPU_STOREOP_STORE, .cycle=true};
        // SDL_GPURenderPass * RenderPass = SDL_BeginGPURenderPass(Command, &Target, 1, NULL);
        // SDL_BindGPUGraphicsPipeline(RenderPass, Pipeline);
        // SDL_GPUViewport Viewport = {.x=-5, .y=-5, .w=10, .h=10};
        // SDL_SetGPUViewport(RenderPass, &Viewport);

        // Upload instance data for paddles
        // PaddleInstances[0] = {Left.x, Left.y};
        // PaddleInstances[1] = {Right.x, Right.y};
        // CoSS_UploadGPUInfo PaddleInstancesInfo = {.BufferUsage=SDL_GPU_BUFFERUSAGE_VERTEX, .Cycling=true};
        // CoSS_UploadGPU(PaddleInstances, sizeof(PaddleInstances), Device, &PaddleInstancesInfo);


        // SDL_GPUBufferBinding PaddleBindings[] = {{.buffer=PaddleVerticesBuffer, .offset=0}, {.buffer=PaddleInstancesBuffer, .offset=0}};
        // SDL_BindGPUVertexBuffers(RenderPass, 0, PaddleBindings, SDL_arraysize(PaddleBindings));


        // SDL_DrawGPUPrimitives(RenderPass, 3, 2, 0, 0);


        // Draw paddles and balls
        for (int i = 0; i < Balls.size(); i++){
            Balls[i].Render(Render);
        }
        SDL_SetRenderDrawColorFloat(Render, 1, 1, 1, 1);
        SDL_RenderFillRect(Render, &Left);
        SDL_RenderFillRect(Render, &Right);

        // Draw floor and ceiling
        SDL_FRect Border;
        Border = {WindowRect.x, WindowRect.y, WindowRect.w, float(-8*RenderScale)};
        SDL_RenderFillRect(Render, &Border);
        Border = {WindowRect.x, WindowRect.y+WindowRect.h, WindowRect.w, float(8*RenderScale)};
        SDL_RenderFillRect(Render, &Border);

        // Draw text
        Score.Render(Render);
        EvenText.Color.a = EvenTimer*255;
        EvenText.Render(Render);

        // Draw pause screen
        SDL_SetRenderDrawColorFloat(Render, 0, 0, 0, (float)PauseTimer/2);
        SDL_RenderFillRect(Render, &ScreenRect);
        Menu.Color.a = PauseTimer*255;
        Menu.Render(Render);


        // Push to screen
        // SDL_EndGPURenderPass(RenderPass);
        // SDL_SubmitGPUCommandBuffer(Command);
        SDL_RenderPresent(Render);
    }

    // SDL_DestroyGPUDevice(Device);
    SDL_DestroyRenderer(Render);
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
