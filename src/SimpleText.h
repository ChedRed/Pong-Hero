#include <SDL3/SDL_render.h>
#include <vector>
#include <string>
#include <SDL3/SDL.h>
#include "Vector2.h"


class SimpleText{
public:

SimpleText();
void Init(std::string text, Vector2 position, float height, SDL_Color color);
bool Render(SDL_Renderer * Render);
Vector2 Position;
std::string Text;
SDL_Color Color;
float Height;
private:
std::string CharacterString = "0123456789:ABCDEFGHIJKLMNOPQRSTUVWXYZ ";
std::vector<int> Characters = {31599, 11415, 29671, 29391, 23497, 31183, 31215, 29257, 31727, 31689, 1040, 31725, 31663, 31015, 27502, 31143, 31140, 31023, 23533, 29847, 29846, 23469, 18727, 24429, 31597, 11114, 31716, 31601, 31661, 14798, 29842, 23407, 23402, 23421, 23213, 23186, 29351, 0};
};


inline SimpleText::SimpleText(){ }


inline void SimpleText::Init(std::string text, Vector2 position, float height, SDL_Color color){
    Position = position;
    Height = height;
    Color = color;
    Text = text;
}


inline bool SimpleText::Render(SDL_Renderer * Render){
    SDL_SetRenderDrawColor(Render, Color.r, Color.g, Color.b, Color.a);
    SDL_FRect TempRect;
    float Pixel = Height*float(.2);
    for             (int i = 0; i < Text.size(); i++){
        for         (int y = 0; y < 5; y++){
            for     (int x = 0; x < 3; x++){
                int PixelPos = (3*y)+x;
                if (Characters[CharacterString.find(Text[i])] != 0){
                    if ((Characters[CharacterString.find(Text[i])] >> (14-PixelPos)) & 1){
                        TempRect = {(x*Pixel)+(Position.x-((Pixel*3*Text.size()/2)+(Pixel*((float)Text.size()-1)/2)))+float(i*Pixel*4), Position.y-(Height/2)+(y*Pixel), Pixel, Pixel};
                        SDL_RenderFillRect(Render, &TempRect);
                    }
                }
            }
        }
    }

    return true;
}
