#include "ball.h"
#include <cmath>
#include <iostream>

Ball::Ball(Vector2 position, Vector2 velocity, SDL_FRect rect, float maxBallSpeed){
    MaxBallSpeed = maxBallSpeed;
    Position = position;
    Velocity = velocity;
    Rect = rect;
}

bool Ball::Update(UpdateData Data){
    if (Dead || (!Dead && Fade == 0)){
        Position += Velocity * Data.DeltaTime;
    }

    if (Position.y < Data.WindowRect.y + 8) {
        Velocity.y = fabs(Velocity.y);
        Position.y = (Data.WindowRect.y+8)+((Data.WindowRect.y+8)-Position.y);
    }
    else if (Position.y + Rect.h + 8 > Data.WindowRect.y + Data.WindowRect.h) {
        Velocity.y = -fabs(Velocity.y);
        Position.y = (Data.WindowRect.y + Data.WindowRect.h - 8)-((Position.y + Rect.h)-(Data.WindowRect.y + Data.WindowRect.h - 8))-Rect.h;
    }

    if (Data.Left.y + Data.Left.h > Position.y && Data.Left.y < Position.y + Rect.h){
        if (Position.x < Data.Left.x + Data.Left.w && !Dead){
            Velocity.x = fabs(Velocity.x);
            Velocity *= 1.1;
            Velocity.y -= pow((((Data.Left.y+Data.Left.h-(Position.y+(Rect.h/2)))/Data.Left.h)*2)-1, 5)*Velocity.Magnitude()/2;
            Position.x = Data.Left.x + Data.Left.w + (Data.Left.x + Data.Left.w - Position.x);
        }
    }
    else{
        if (Position.x < Data.Left.x + Data.Left.w && !Dead){
            Data.Scores->y++;
            Dead = true;
            Data.Score->Text = std::to_string(Data.Scores->x) + ":" + std::to_string(Data.Scores->y);
            if ((int)std::to_string(Data.Scores->x).length() - (int)std::to_string(Data.Scores->y).length() < 0){
                Data.Score->Text = (std::string(" ", std::to_string(Data.Scores->x).length() - std::to_string(Data.Scores->y).length())) + Data.Score->Text;
            }
            else{
                Data.Score->Text += (std::string(" ", abs((int)std::to_string(Data.Scores->x).length() - (int)std::to_string(Data.Scores->y).length())));
            }
        }
    }
    if (Data.Right.y + Data.Right.h > Position.y && Data.Right.y < Position.y + Rect.h){
        if (Position.x > Data.WindowRect.w - (Data.WindowRect.w - Data.Right.x + Data.Right.w) && !Dead){
            Velocity.x = -fabs(Velocity.x);
            Velocity *= 1.1;
            Velocity.y -= pow((((Data.Right.y+Data.Right.h-(Position.y+(Rect.h/2)))/Data.Right.h)*2)-1, 5)*Velocity.Magnitude()/2;
            Position.x = Data.Right.x - Rect.w - ((Position.x + Rect.w) - Data.Right.x);
        }
    }
    else{
        if (Position.x > Data.WindowRect.w - (Data.WindowRect.w - Data.Right.x + Data.Right.w) && !Dead){
            Data.Scores->x++;
            Dead = true;
            Data.Score->Text = std::to_string(Data.Scores->x) + ":" + std::to_string(Data.Scores->y);
            if ((int)std::to_string(Data.Scores->x).length() - (int)std::to_string(Data.Scores->y).length() < 0){
                Data.Score->Text = (std::string(" ", std::to_string(Data.Scores->x).length() - std::to_string(Data.Scores->y).length())) + Data.Score->Text;
            }
            else{
                Data.Score->Text += (std::string(" ", abs((int)std::to_string(Data.Scores->x).length() - (int)std::to_string(Data.Scores->y).length())));
            }
        }
    }
    if (Velocity.Magnitude() > MaxBallSpeed){
        Velocity.Magnitude(MaxBallSpeed);
    }
    Rect.x = Position.x;
    Rect.y = Position.y;

    if (Dead){
        Fade = fmin(3, fmax(0, Fade+(Data.DeltaTime*Velocity.Magnitude()/100)));
    }
    else {
        Fade = fmin(3, fmax(0, Fade-Data.DeltaTime));
    }
    return true;
}

bool Ball::UpdateWindow(Vector2 Translation){
    Position -= Translation;
    return true;
}
