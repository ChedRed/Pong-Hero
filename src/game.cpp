#include "ball.h"
#include "CoSS.h"
#include "MoreMaths.h"
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_gpu.h>
#include <iostream>


std::vector<Ball> Balls;
iVector2 Scores = iVector2(0, 0);
float PaddleHeight;
float MaxBallSpeed;
SDL_FRect Left;
SDL_FRect Right;
Vector2 LeftPos;
Vector2 RightPos;
bool NewDirection = false;


SimpleText Score;
SimpleText Menu;
SimpleText EvenText;

float Viewport[4];
float Windowport[4];

SDL_GPUBuffer * UVsBuffer;
CoSS_Point UVs[4] = {{0, 0}, {1, 0}, {0, 1}, {1, 1}};

SDL_GPUBuffer * InternalSceneVerticesBuffer;
CoSS_Point InternalSceneVertices[4];


SDL_GPUBuffer * PaddleVerticesBuffer;
SDL_GPUBuffer * PaddleInstancesBuffer;
SDL_GPUBuffer * PaddleColorsBuffer;
CoSS_Vertex PaddleVertices[4];
CoSS_Point PaddleInstances[2];
CoSS_Color PaddleColors[2] = {{1, .2, .2, 1}, {.2, .2, 1, 1}};


SDL_GPUBuffer * BallVerticesBuffer;
SDL_GPUBuffer * BallInstancesBuffer;
SDL_GPUBuffer * BallColorsBuffer;
CoSS_Vertex BallVertices[4];
CoSS_Point BallInstances[5] = {{0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}};
CoSS_Color BallColors[5] = {{1, 1, 1, 1}, {1, 1, 1, 1}, {1, 1, 1, 1}, {1, 1, 1, 1}, {1, 1, 1, 1}};

CoSS_Vertex CharVertices[4] = {{0, 0}, {24, 0}, {0, 25}, {24, 25}};
SDL_GPUBuffer * CharBuffer;


void Init(SDL_GPUDevice * Device, SDL_FRect WindowRect, Vector2 ViewportSize, float RenderScale){
    PaddleHeight = 64;
    MaxBallSpeed = 1024;
    Left = {WindowRect.x+(8), WindowRect.y+(WindowRect.h/2)-(PaddleHeight/2)-(8), (float)8, PaddleHeight};
    Right = {WindowRect.x+WindowRect.w-(16), WindowRect.y+(WindowRect.h/2)-(PaddleHeight/2)-(8), (float)8, PaddleHeight};
    LeftPos = Vector2(WindowRect.y+(WindowRect.h/2)-(PaddleHeight/2-(8)), 0);
    RightPos = Vector2(WindowRect.y+(WindowRect.h/2)-(PaddleHeight/2-(8)), 0);

    Viewport[0] = ViewportSize.x;
    Viewport[1] = ViewportSize.y;
    Viewport[2] = RenderScale;

    Windowport[0] = WindowRect.x;
    Windowport[1] = WindowRect.y;
    Windowport[2] = WindowRect.w;
    Windowport[3] = WindowRect.h;

    InternalSceneVertices[0] = {WindowRect.x / ViewportSize.x, WindowRect.y / ViewportSize.y};
    InternalSceneVertices[1] = {(WindowRect.x + WindowRect.w) / ViewportSize.x, WindowRect.y / ViewportSize.y};
    InternalSceneVertices[2] = {WindowRect.x / ViewportSize.x, (WindowRect.y + WindowRect.h) / ViewportSize.y};
    InternalSceneVertices[3] = {(WindowRect.x + WindowRect.w) / ViewportSize.x, (WindowRect.y + WindowRect.h) / ViewportSize.y};

    UVsBuffer = CoSS_UploadGPUBuffer(Device, UVs, sizeof(UVs), &CoSS_UploadGPUInfoGeneric.VertexCycling);
    CharBuffer = CoSS_UploadGPUBuffer(Device, &CharVertices, sizeof(CharVertices), &CoSS_UploadGPUInfoGeneric.VertexCycling);
    InternalSceneVerticesBuffer = CoSS_UploadGPUBuffer(Device, InternalSceneVertices, sizeof(InternalSceneVertices), &CoSS_UploadGPUInfoGeneric.VertexCycling);

    Score.Init("0:0", Vector2(ViewportSize.x/2, WindowRect.y-(23)), 15, SDL_Color(255, 255, 255, 255));
    Menu.Init("PAUSED", Vector2(ViewportSize.x/2, ViewportSize.y/2), 24, SDL_Color(255, 255, 255, 0));
    EvenText.Init("NONE", Vector2(ViewportSize.x/2, WindowRect.y-(23)), 15, SDL_Color(255, 255, 255, 255));

    // Create paddle vertices and instance data
    PaddleVertices[0] = {0, 0, 1, 1, 1, 1};
    PaddleVertices[1] = {(float)8, 0, 1, 1, 1, 1};
    PaddleVertices[2] = {0, PaddleHeight, 1, 1, 1, 1};
    PaddleVertices[3] = {(float)8, PaddleHeight, 1, 1, 1, 1};
    PaddleInstances[0] = {Left.x, Left.y};
    PaddleInstances[1] = {Right.x, Right.y};


    // Upload paddle data to GPU
    PaddleVerticesBuffer = CoSS_UploadGPUBuffer(Device, PaddleVertices, sizeof(PaddleVertices), &CoSS_UploadGPUInfoGeneric.VertexCycling);
    PaddleInstancesBuffer = CoSS_UploadGPUBuffer(Device, PaddleInstances, sizeof(PaddleInstances), &CoSS_UploadGPUInfoGeneric.VertexCycling);
    PaddleColorsBuffer = CoSS_UploadGPUBuffer(Device, PaddleColors, sizeof(PaddleColors), &CoSS_UploadGPUInfoGeneric.VertexCycling);


    // Create ball vertices
    BallVertices[0] = {0, 0, 1, 1, 1, 1};
    BallVertices[1] = {(float)8, 0, 1, 1, 1, 1};
    BallVertices[2] = {0, (float)8, 1, 1, 1, 1};
    BallVertices[3] = {(float)8, (float)8, 1, 1, 1, 1};


    // Upload ball vertex data to GPU
    BallVerticesBuffer = CoSS_UploadGPUBuffer(Device, BallVertices, sizeof(BallVertices), &CoSS_UploadGPUInfoGeneric.VertexCycling);
    BallInstancesBuffer = CoSS_UploadGPUBuffer(Device, BallInstances, sizeof(BallInstances), &CoSS_UploadGPUInfoGeneric.VertexCycling);
    BallColorsBuffer = CoSS_UploadGPUBuffer(Device, BallColors, sizeof(BallColors), &CoSS_UploadGPUInfoGeneric.VertexCycling);
}


void Resize(SDL_GPUDevice * Device, Vector2 LastSize, Vector2 NewSize, SDL_FRect * WindowRect, float * RenderScale){
    (*WindowRect).x = (NewSize.x/2)-((*WindowRect).w/2);
    (*WindowRect).y = (NewSize.y/2)-((*WindowRect).h/2)+23;
    Left.x = (*WindowRect).x+(8);
    Right.x = (*WindowRect).x+(*WindowRect).w-16;
    LeftPos.x -= (LastSize.y - NewSize.y)/2;
    RightPos.x -= (LastSize.y - NewSize.y)/2;
    for (int i = 0; i < Balls.size(); i++){
        Balls[i].UpdateWindow((LastSize - NewSize)/2);
    }
    Score.Position = Vector2(NewSize.x/2, (*WindowRect).y-23);
    Menu.Position = Vector2(NewSize/2);
    EvenText.Position = Vector2(NewSize.x/2, (*WindowRect).y-23);

    *RenderScale = ((NewSize.x/(*WindowRect).w<NewSize.y/((*WindowRect).h+46))?(NewSize.x/(*WindowRect).w):(NewSize.y/((*WindowRect).h+46)));

    Viewport[0] = NewSize.x;
    Viewport[1] = NewSize.y;
    Viewport[2] = *RenderScale;


    Windowport[0] = (*WindowRect).x;
    Windowport[1] = (*WindowRect).y;
    Windowport[2] = (*WindowRect).w;
    Windowport[3] = (*WindowRect).h;

    InternalSceneVertices[0] = {(*WindowRect).x , (*WindowRect).y};
    InternalSceneVertices[1] = {((*WindowRect).x + (*WindowRect).w), (*WindowRect).y};
    InternalSceneVertices[2] = {(*WindowRect).x, ((*WindowRect).y + (*WindowRect).h)};
    InternalSceneVertices[3] = {((*WindowRect).x + (*WindowRect).w), ((*WindowRect).y + (*WindowRect).h)};

    CoSS_UploadGPUBuffer(Device, InternalSceneVertices, sizeof(InternalSceneVertices), &CoSS_UploadGPUInfoGeneric.VertexCycling, InternalSceneVerticesBuffer);
}


void Update(SDL_GPUDevice * Device, float DialTime, const bool * Keystates, SDL_FRect WindowRect){


    if (Keystates[SDL_SCANCODE_W]){
        LeftPos.y -= 1024 * DialTime;
    }
    if (Keystates[SDL_SCANCODE_S]){
        LeftPos.y += 1024 * DialTime;
    }
    if (Keystates[SDL_SCANCODE_I]){
        RightPos.y -= 1024 * DialTime;
    }
    if (Keystates[SDL_SCANCODE_K]){
        RightPos.y += 1024 * DialTime;
    }
    if (!Keystates[SDL_SCANCODE_W] && !Keystates[SDL_SCANCODE_S]){
        LeftPos.y = sign(LeftPos.y) * fmax(0, fabs(LeftPos.y) - (1440 * DialTime));
    }
    if (!Keystates[SDL_SCANCODE_I] && !Keystates[SDL_SCANCODE_K]){
        RightPos.y = sign(RightPos.y) * fmax(0, fabs(RightPos.y) - (1440 * DialTime));
    }


    LeftPos.y = fmax(-512, fmin(512, LeftPos.y));
    RightPos.y = fmax(-512, fmin(512, RightPos.y));


    // Update paddles
    LeftPos.x += LeftPos.y * DialTime;
    RightPos.x += RightPos.y * DialTime;
    if (LeftPos.x < WindowRect.y + 9){
        LeftPos.x = WindowRect.y + 9;
        LeftPos.y = 0;
    }
    else if (LeftPos.x + Left.h - WindowRect.y + 8 > WindowRect.h){
        LeftPos.x = WindowRect.h - Left.h + WindowRect.y - 8;
        LeftPos.y = 0;
    }
    if (RightPos.x < WindowRect.y + 9){
        RightPos.x = WindowRect.y + 9;
        RightPos.y = 0;
    }
    else if (RightPos.x + Right.h - WindowRect.y + 8 > WindowRect.h){
        RightPos.x = WindowRect.h - Right.h + WindowRect.y - 8;
        RightPos.y = 0;
    }
    Left.y = LeftPos.x;
    Right.y = RightPos.x;
    PaddleInstances[0] = {Left.x, Left.y};
    PaddleInstances[1] = {Right.x, Right.y};
    CoSS_UploadGPUBuffer(Device, PaddleInstances, sizeof(PaddleInstances), &CoSS_UploadGPUInfoGeneric.VertexCycling, PaddleInstancesBuffer);


    int Erased = 0;
    bool Update = false;
    Vector2 HalfWindow = {WindowRect.x+(WindowRect.w/2), WindowRect.y+(WindowRect.h/2)};
    UpdateData Data = {DialTime, WindowRect, Left, Right, LeftPos, RightPos, &Score, &Scores};

    for (int i = 0; i < Balls.size(); i++){
        if (Balls[i-Erased].Dead && Balls[i-Erased].Fade == 3){
            Balls.erase(Balls.begin() + i - Erased);
            Erased++;
        }
        else {
            Balls[i-Erased].Update(Data);
            if (Balls[i-Erased].Fade != 3){
                BallColors[i-Erased].color[3] = fmax(0, fmin(1, 1-Balls[i-Erased].Fade));
                Update = true;
            }
        }
    }

    if (Update) {
        CoSS_UploadGPUBuffer(Device, BallColors, sizeof(BallColors), &CoSS_UploadGPUInfoGeneric.VertexCycling, BallColorsBuffer);
    }

    if (Balls.size() == 0){
        if (Balls.size() >= 5){
            Balls.pop_back();
        }

        Vector2 NewPos = {HalfWindow.x-4, HalfWindow.y-4};
        Vector2 NewVel = {float(NewDirection*2-1)*128, 128};
        SDL_FRect NewRect = {0, 0, 8, 8};
        Balls.push_back(Ball(NewPos, NewVel, NewRect, MaxBallSpeed));
        NewDirection = !NewDirection;
    }
    for (int i = 0; i < Balls.size(); i++){
        BallInstances[i] = {Balls[i].Position.x, Balls[i].Position.y};
        CoSS_UploadGPUBuffer(Device, BallInstances, sizeof(BallInstances), &CoSS_UploadGPUInfoGeneric.VertexCycling, BallInstancesBuffer);
    }
}

void RenderInternalScene(SDL_GPUCommandBuffer * Command, SDL_GPURenderPass * RenderPass, SDL_GPUTexture * LastFrame, float RenderScale){
    // Upload uniform data
    SDL_PushGPUVertexUniformData(Command, 0, &Viewport, sizeof(Viewport));
    SDL_PushGPUFragmentUniformData(Command, 0, &Windowport, sizeof(Windowport));

    SDL_GPUBufferBinding SceneBindings[2] = {{.buffer=InternalSceneVerticesBuffer, .offset=0}, {.buffer=UVsBuffer, .offset=0}};
    SDL_BindGPUVertexBuffers(RenderPass, 0, SceneBindings, SDL_arraysize(SceneBindings));

    SDL_DrawGPUPrimitives(RenderPass, 4, 1, 0, 0);
}

void RenderObjects(SDL_GPUDevice * Device, SDL_GPUCommandBuffer * Command, SDL_GPURenderPass * RenderPass, float RenderScale){
    // Upload uniform data
    SDL_PushGPUVertexUniformData(Command, 0, &Viewport, sizeof(Viewport));


    // Bind paddle data
    SDL_GPUBufferBinding PaddleBindings[3] = {{.buffer=PaddleVerticesBuffer, .offset=0}, {.buffer=PaddleInstancesBuffer, .offset=0}, {.buffer=PaddleColorsBuffer, .offset=0}};
    SDL_BindGPUVertexBuffers(RenderPass, 0, PaddleBindings, SDL_arraysize(PaddleBindings));

    // Render paddles
    SDL_DrawGPUPrimitives(RenderPass, 4, 2, 0, 0);


    // Bind ball data
    SDL_GPUBufferBinding BallBindings[3] = {{.buffer=BallVerticesBuffer, .offset=0}, {.buffer=BallInstancesBuffer, .offset=0}, {.buffer=BallColorsBuffer, .offset=0}};
    SDL_BindGPUVertexBuffers(RenderPass, 0, BallBindings, SDL_arraysize(BallBindings));

    // Render balls
    SDL_DrawGPUPrimitives(RenderPass, 4, Balls.size(), 0, 0);
}

void RenderUI(SDL_GPUCommandBuffer * Command, SDL_GPURenderPass * RenderPass, SDL_GPUSampler * Sampler, SDL_GPUTexture * CharAtlas, float RenderScale){
    // Upload uniform data
    SDL_PushGPUVertexUniformData(Command, 0, &Viewport, sizeof(Viewport));
    SDL_GPUTextureSamplerBinding CharSampler = {.texture=CharAtlas, .sampler=Sampler};
    SDL_BindGPUFragmentSamplers(RenderPass, 0, &CharSampler, 1);

    SDL_GPUBufferBinding CharBindings[2] = {{.buffer=CharBuffer, .offset=0}, {.buffer=UVsBuffer, .offset=0}};
    SDL_BindGPUVertexBuffers(RenderPass, 0, CharBindings, SDL_arraysize(CharBindings));
    SDL_DrawGPUPrimitives(RenderPass, 4, 1, 0, 0);

    // // Draw text
    // Score.Render(Render);
    // EvenText.Color.a = EvenTimer*255;
    // EvenText.Render(Render);

    // // Draw pause screen
    // SDL_SetRenderDrawColorFloat(Render, 0, 0, 0, (float)PauseTimer/2);
    // SDL_RenderFillRect(Render, &ScreenRect);
    // Menu.Color.a = PauseTimer*255;
    // Menu.Render(Render);
}
