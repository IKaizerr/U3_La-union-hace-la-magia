#pragma once

#include "raylib.h"
#include "box2d.h"

class Ground
{
private:

    b2Body* body;

    int screenWidth;
    int screenHeight;

public:

    Ground(
        b2World& world,
        int width,
        int height
    );

    void Draw();
};