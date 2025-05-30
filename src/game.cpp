#include "ball.h"
#include "CoSS.h"
#include "MoreMaths.h"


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


SDL_GPUBuffer * PaddleVerticesBuffer;
SDL_GPUBuffer * PaddleInstancesBuffer;
CoSS_Vertex PaddleVertices[4];
CoSS_Point PaddleInstances[2];


void Init(SDL_GPUDevice * Device, int RenderScale, SDL_FRect WindowRect, SDL_FRect ScreenRect, Vector2 ViewportSize){
    PaddleHeight = 64*RenderScale;
    MaxBallSpeed = 1024*RenderScale;
    Left = {WindowRect.x+(8*RenderScale), WindowRect.y+(WindowRect.h/2)-(PaddleHeight/2), (float)8*RenderScale, PaddleHeight};
    Right = {WindowRect.x+WindowRect.w-(16*RenderScale), WindowRect.y+(WindowRect.h/2)-(PaddleHeight/2), (float)8*RenderScale, PaddleHeight};
    LeftPos = Vector2(WindowRect.y+(WindowRect.h/2)-(PaddleHeight/2), 0);
    RightPos = Vector2(WindowRect.y+(WindowRect.h/2)-(PaddleHeight/2), 0);


    Score.Init("0:0", Vector2(ViewportSize.x/2, WindowRect.y-(23*RenderScale)), 15*RenderScale, SDL_Color(255, 255, 255, 255));
    Menu.Init("PAUSED", Vector2(ViewportSize/2), 24*RenderScale, SDL_Color(255, 255, 255, 0));
    EvenText.Init("NONE", Vector2(ViewportSize.x/2, WindowRect.y-(23*RenderScale)), 15*RenderScale, SDL_Color(255, 255, 255, 255));

    // Create paddle vertices and instance data
    PaddleVertices[0] = {0, 0, 1, 1, 1, 0};
    PaddleVertices[1] = {(float)8*RenderScale, 0, 1, 1, 1, 1};
    PaddleVertices[2] = {0, PaddleHeight, 1, 1, 1, 1};
    PaddleVertices[3] = {(float)8*RenderScale, PaddleHeight, 1, 1, 1, 1};
    PaddleInstances[0] = {Left.x * RenderScale, Left.y * RenderScale};
    PaddleInstances[1] = {Right.x * RenderScale, Right.y * RenderScale};
    CoSS_TransformVerticesToShader(PaddleVertices, 4, ScreenRect);
    CoSS_TransformPointsToShader(PaddleInstances, 2, ScreenRect);


    // Upload data to GPU
    CoSS_UploadGPUInfo PaddleVerticesInfo = {.BufferUsage = SDL_GPU_BUFFERUSAGE_VERTEX, .Cycling=false};
    CoSS_UploadGPUInfo PaddleInstancesInfo = {.BufferUsage = SDL_GPU_BUFFERUSAGE_VERTEX, .Cycling=true};
    PaddleVerticesBuffer = CoSS_UploadGPU(PaddleVertices, sizeof(PaddleVertices), Device, &PaddleVerticesInfo);
    PaddleInstancesBuffer = CoSS_UploadGPU(PaddleInstances, sizeof(PaddleInstances), Device, &PaddleInstancesInfo);
}



void Tick(float DialTime, int RenderScale, const bool * Keystates, SDL_FRect WindowRect){
    UpdateData Data = {DialTime, RenderScale, WindowRect, Left, Right, LeftPos, RightPos, &Score, &Scores};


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

void Render(SDL_GPUDevice * Device, SDL_GPURenderPass * RenderPass, SDL_FRect ScreenRect){
    // Upload instance data for paddles
    PaddleInstances[0] = {Left.x, Left.y};
    PaddleInstances[1] = {Right.x, Right.y};
    CoSS_TransformPointsToShader(PaddleInstances, 2, ScreenRect);

    CoSS_UploadGPUInfo PaddleInstancesInfo = {.BufferUsage=SDL_GPU_BUFFERUSAGE_VERTEX, .Cycling=true};
    CoSS_UploadGPU(PaddleInstances, sizeof(PaddleInstances), Device, &PaddleInstancesInfo, PaddleInstancesBuffer);


    SDL_GPUBufferBinding PaddleBindings[] = {{.buffer=PaddleVerticesBuffer, .offset=0}, {.buffer=PaddleInstancesBuffer, .offset=0}};
    SDL_BindGPUVertexBuffers(RenderPass, 0, PaddleBindings, SDL_arraysize(PaddleBindings));


    SDL_DrawGPUPrimitives(RenderPass, 4, 2, 0, 0);
}
