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


SimpleText Score;
SimpleText Menu;
SimpleText EvenText;


SDL_GPUBuffer * ViewportBuffer;
float Viewport[4];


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


void Init(SDL_GPUDevice * Device, int RenderScale, SDL_FRect WindowRect, SDL_FRect ScreenRect){
    PaddleHeight = 64*RenderScale;
    MaxBallSpeed = 1024*RenderScale;
    Left = {WindowRect.x+(8*RenderScale), WindowRect.y+(WindowRect.h/2)-(PaddleHeight/2), (float)8*RenderScale, PaddleHeight};
    Right = {WindowRect.x+WindowRect.w-(16*RenderScale), WindowRect.y+(WindowRect.h/2)-(PaddleHeight/2), (float)8*RenderScale, PaddleHeight};
    LeftPos = Vector2(WindowRect.y+(WindowRect.h/2)-(PaddleHeight/2), 0);
    RightPos = Vector2(WindowRect.y+(WindowRect.h/2)-(PaddleHeight/2), 0);

    Viewport[0] = ScreenRect.x;
    Viewport[1] = ScreenRect.y;
    Viewport[2] = ScreenRect.w;
    Viewport[3] = ScreenRect.h;

    Score.Init("0:0", Vector2(ScreenRect.w/2, WindowRect.y-(23*RenderScale)), 15*RenderScale, SDL_Color(255, 255, 255, 255));
    Menu.Init("PAUSED", Vector2(ScreenRect.w/2, ScreenRect.h/2), 24*RenderScale, SDL_Color(255, 255, 255, 0));
    EvenText.Init("NONE", Vector2(ScreenRect.w/2, WindowRect.y-(23*RenderScale)), 15*RenderScale, SDL_Color(255, 255, 255, 255));

    // Create paddle vertices and instance data
    PaddleVertices[0] = {0, 0, 1, 1, 1, 1};
    PaddleVertices[1] = {(float)8*RenderScale, 0, 1, 1, 1, 1};
    PaddleVertices[2] = {0, PaddleHeight, 1, 1, 1, 1};
    PaddleVertices[3] = {(float)8*RenderScale, PaddleHeight, 1, 1, 1, 1};
    PaddleInstances[0] = {Left.x * RenderScale, Left.y * RenderScale};
    PaddleInstances[1] = {Right.x * RenderScale, Right.y * RenderScale};


    // Upload paddle data to GPU
    PaddleVerticesBuffer = CoSS_UploadGPU(PaddleVertices, sizeof(PaddleVertices), Device, &CoSS_UploadGPUInfoGeneric.VertexCycling);
    PaddleInstancesBuffer = CoSS_UploadGPU(PaddleInstances, sizeof(PaddleInstances), Device, &CoSS_UploadGPUInfoGeneric.VertexCycling);
    PaddleColorsBuffer = CoSS_UploadGPU(PaddleColors, sizeof(PaddleColors), Device, &CoSS_UploadGPUInfoGeneric.VertexCycling);


    // Create ball vertices
    BallVertices[0] = {0, 0, 1, 1, 1, 1};
    BallVertices[1] = {(float)8*RenderScale, 0, 1, 1, 1, 1};
    BallVertices[2] = {0, (float)8*RenderScale, 1, 1, 1, 1};
    BallVertices[3] = {(float)8*RenderScale, (float)8*RenderScale, 1, 1, 1, 1};


    // Upload ball vertex data to GPU
    BallVerticesBuffer = CoSS_UploadGPU(BallVertices, sizeof(BallVertices), Device, &CoSS_UploadGPUInfoGeneric.VertexCycling);
    BallInstancesBuffer = CoSS_UploadGPU(BallInstances, sizeof(BallInstances), Device, &CoSS_UploadGPUInfoGeneric.VertexCycling);
    BallColorsBuffer = CoSS_UploadGPU(BallColors, sizeof(BallColors), Device, &CoSS_UploadGPUInfoGeneric.VertexCycling);
}


void Resize(SDL_GPUDevice * Device, Vector2 LastSize, Vector2 NewSize, int RenderScale, SDL_FRect * ScreenRect, SDL_FRect * WindowRect){
    *ScreenRect = {0, 0, NewSize.x, NewSize.y};
    (*WindowRect).x = (NewSize.x/2)-((*WindowRect).w/2);
    (*WindowRect).y = (15*RenderScale)+(NewSize.y/2)-((*WindowRect).h/2);
    Left.x = (*WindowRect).x+(8*RenderScale);
    Right.x = (*WindowRect).x+(*WindowRect).w-(16*RenderScale);
    LeftPos.x -= (LastSize.y - NewSize.y)/2;
    RightPos.x -= (LastSize.y - NewSize.y)/2;
    for (int i = 0; i < Balls.size(); i++){
        Balls[i].UpdateWindow((LastSize - NewSize)/2);
    }
    Score.Position = Vector2(NewSize.x/2, (*WindowRect).y-(23*RenderScale));
    Menu.Position = Vector2(NewSize/2);
    EvenText.Position = Vector2(NewSize.x/2, (*WindowRect).y-(23*RenderScale));

    Viewport[0] = (*ScreenRect).x;
    Viewport[1] = (*ScreenRect).y;
    Viewport[2] = (*ScreenRect).w;
    Viewport[3] = (*ScreenRect).h;
}


void Update(SDL_GPUDevice * Device, float DialTime, int RenderScale, const bool * Keystates, SDL_FRect WindowRect, SDL_FRect ScreenRect){
    UpdateData Data = {DialTime, RenderScale, WindowRect, Left, Right, LeftPos, RightPos, &Score, &Scores};
    std::cout << ScreenRect.w << ", " << ScreenRect.h << std::endl;

    int Erased = 0;
    iVector2 Side;
    Vector2 HalfWindow = {WindowRect.x+(WindowRect.w/2), WindowRect.y+(WindowRect.h/2)};

    for (int i = 0; i < Balls.size(); i++){
        if (Balls[i-Erased].Dead && Balls[i-Erased].Fade == 3){
            Balls.erase(Balls.begin() + i - Erased);
            Erased++;
        }
        else {
            Balls[i-Erased].Update(Data);
            if (Balls[i-Erased].Fade != 3){
                BallColors[i-Erased].color[3] = fmax(0, fmin(1, 1-Balls[i-Erased].Fade));
                CoSS_UploadGPU(BallColors, sizeof(BallColors), Device, &CoSS_UploadGPUInfoGeneric.VertexCycling, BallColorsBuffer); // TODO: Made it run once at the end if any have updated
            }

            if (Balls[i-Erased].Position.x < (WindowRect.x+(WindowRect.w/2))){
                Side.x++;
            }
            else {
                Side.y++;
            }
        }
    }
    if (Balls.size() == 0){

        if (Balls.size() >= 10000){
            Balls.pop_back();
        }

        float FourScale = 4*RenderScale;
        Vector2 NewPos = {HalfWindow.x-(FourScale), HalfWindow.y-FourScale};
        Vector2 NewVel = {((64*(Side.x<Side.y))-32)*FourScale, 32*FourScale};
        SDL_FRect NewRect = {0, 0, 2*FourScale, 2*FourScale};
        Balls.push_back(Ball(NewPos, NewVel, NewRect, MaxBallSpeed));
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
}

void Render(SDL_GPUDevice * Device, SDL_GPUCommandBuffer * Command, SDL_GPURenderPass * RenderPass, SDL_FRect ScreenRect){
    // Upload uniform data
    std::cout << Viewport[0] << ", " << Viewport[1] << ", " << Viewport[2] << ", " << Viewport[3] << std::endl;
    SDL_PushGPUVertexUniformData(Command, 0, &Viewport, sizeof(Viewport));


    // Upload instance data for paddles
    PaddleInstances[0] = {Left.x, Left.y};
    PaddleInstances[1] = {Right.x, Right.y};
    CoSS_UploadGPU(PaddleInstances, sizeof(PaddleInstances), Device, &CoSS_UploadGPUInfoGeneric.VertexCycling, PaddleInstancesBuffer);


    // Bind paddle data
    SDL_GPUBufferBinding PaddleBindings[3] = {{.buffer=PaddleVerticesBuffer, .offset=0}, {.buffer=PaddleInstancesBuffer, .offset=0}, {.buffer=PaddleColorsBuffer, .offset=0}};
    SDL_BindGPUVertexBuffers(RenderPass, 0, PaddleBindings, SDL_arraysize(PaddleBindings));


    // Render paddles
    SDL_DrawGPUPrimitives(RenderPass, 4, 2, 0, 0);


    // Update ball data
    for (int i = 0; i < Balls.size(); i++){
        BallInstances[i] = {Balls[i].Position.x, Balls[i].Position.y};
        CoSS_UploadGPU(BallInstances, sizeof(BallInstances), Device, &CoSS_UploadGPUInfoGeneric.VertexCycling, BallInstancesBuffer);
    }

    // Bind ball data
    SDL_GPUBufferBinding BallBindings[3] = {{.buffer=BallVerticesBuffer, .offset=0}, {.buffer=BallInstancesBuffer, .offset=0}, {.buffer=BallColorsBuffer, .offset=0}};
    SDL_BindGPUVertexBuffers(RenderPass, 0, BallBindings, SDL_arraysize(BallBindings));

    // Render balls
    SDL_DrawGPUPrimitives(RenderPass, 4, Balls.size(), 0, 0);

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
}
