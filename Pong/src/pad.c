#include "pad.h"

void updatepad(Pad* pad,float speedMult){

    int height = GetScreenHeight();

        if (IsKeyDown(pad->Scheme.DownButton)){
            pad->Position.y += GetFrameTime() * pad->Speed*speedMult;
            if(pad->Position.y + pad->Size.y / 2 > height) {
            pad->Position.y = height - pad->Size.y / 2;
        }
    
        }

    if (IsKeyDown(pad->Scheme.UpButton))
    {
        pad->Position.y -= GetFrameTime() * pad->Speed* speedMult;
    
        // Limit the movement on the screen by force setting the value to the uppermost value
        if (pad->Position.y-pad->Size.y/2<0)
        {
           pad->Position.y = pad->Size.y / 2;
        }
        
    }


}

void Drawpad(Pad* pad){
    DrawRectangle(pad->Position.x,pad->Position.y-(pad->Size.y/2),pad->Size.x,pad->Size.y,WHITE);
}