#include <string>
#include <SDL3/SDL.h>
#include "SimpleText.h"
#include "Vector2.h"


class Ball{
public:
Ball(Vector2 position, Vector2 velocity, SDL_FRect rect, float maxBallSpeed);
bool UpdateWindow(Vector2 Translation);
bool Render(SDL_Renderer * Render);
bool Update(float DeltaTime, int RenderScale, SDL_FRect WindowRect, SDL_FRect Left, SDL_FRect Right, Vector2 LeftPos, Vector2 RightPos, SimpleText * Score, iVector2 * Scores);
float MaxBallSpeed;
Vector2 Position;
Vector2 Velocity;
SDL_FRect Rect;
bool Dead = false;
bool ConfirmDead = false;
float Fade = 3;
};
