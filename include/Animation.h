#pragma once

class Animation {
public:

    Animation(int frameStart, int frameEnd, float frameTime);
    
private:
    
    int frameStart;
    int frameEnd;
    float frameTime;

};