#include "ball.h"

Ball::Ball(Vector2 position, Vector2 velocity, SDL_FRect rect, float maxBallSpeed){
    MaxBallSpeed = maxBallSpeed;
    Position = position;
    Velocity = velocity;
    Rect = rect;
}

bool Ball::Update(float DeltaTime, int RenderScale, SDL_FRect WindowRect, SDL_FRect Left, SDL_FRect Right, Vector2 LeftPos, Vector2 RightPos, SimpleText * Score, iVector2 * Scores){
    if (Dead || (!Dead && Fade == 0)){
        Position += Velocity * DeltaTime;
    }

    if (Position.y < WindowRect.y) {
        Velocity.y = fabs(Velocity.y);
        Position.y += 2*(WindowRect.y-Position.y);
    }
    else if (Position.y + Rect.h > WindowRect.y + WindowRect.h) {
        Velocity.y = -fabs(Velocity.y);
        Position.y = WindowRect.y + WindowRect.h - Rect.h;
    }

    if (Left.y + Left.h > Position.y && Left.y < Position.y + Rect.h){
        if (Position.x < Left.x + Left.w && !Dead){
            Velocity.x = fabs(Velocity.x);
            Velocity *= 1.05;
            Velocity.y += (LeftPos.y*RenderScale)/3;
            Position.x = Left.x + Left.w + (Left.x + Left.w - Position.x);
        }
    }
    else{
        if (Position.x < Left.x + Left.w && !Dead){
            Scores->y++;
            Dead = true;
            Score->Text = std::to_string(Scores->x) + ":" + std::to_string(Scores->y);
            if ((int)std::to_string(Scores->x).length() - (int)std::to_string(Scores->y).length() < 0){
                Score->Text = (std::string(" ", std::to_string(Scores->x).length() - std::to_string(Scores->y).length())) + Score->Text;
            }
            else{
                Score->Text += (std::string(" ", abs((int)std::to_string(Scores->x).length() - (int)std::to_string(Scores->y).length())));
            }
        }
    }
    if (Right.y + Right.h > Position.y && Right.y < Position.y + Rect.h){
        if (Position.x > WindowRect.w - (WindowRect.w - Right.x + Right.w) && !Dead){
            Velocity.x = -fabs(Velocity.x);
            Velocity *= 1.05;
            Velocity.y += (RightPos.y*RenderScale)/3;
            Position.x = Right.x - Rect.w - ((Position.x + Rect.w) - Right.x);
        }
    }
    else{
        if (Position.x > WindowRect.w - (WindowRect.w - Right.x + Right.w) && !Dead){
            Scores->x++;
            Dead = true;
            Score->Text = std::to_string(Scores->x) + ":" + std::to_string(Scores->y);
            if ((int)std::to_string(Scores->x).length() - (int)std::to_string(Scores->y).length() < 0){
                Score->Text = (std::string(" ", std::to_string(Scores->x).length() - std::to_string(Scores->y).length())) + Score->Text;
            }
            else{
                Score->Text += (std::string(" ", abs((int)std::to_string(Scores->x).length() - (int)std::to_string(Scores->y).length())));
            }
        }
    }
    if (Velocity.Magnitude() > MaxBallSpeed){
        Velocity.Magnitude(MaxBallSpeed);
    }
    Rect.x = Position.x;
    Rect.y = Position.y;

    if (Dead){
        Fade = fmin(3, fmax(0, Fade+(DeltaTime*Velocity.Magnitude()/100)));
    }
    else {
        Fade = fmin(3, fmax(0, Fade-DeltaTime));
    }
    return true;
}

bool Ball::UpdateWindow(Vector2 Translation){
    Position -= Translation;

    return true;
}

bool Ball::Render(SDL_Renderer * Render){
    SDL_SetRenderDrawColorFloat(Render, 1, 1, 1, fmax(0, fmin(1, 1-Fade)));
    return SDL_RenderFillRect(Render, &Rect);
}
