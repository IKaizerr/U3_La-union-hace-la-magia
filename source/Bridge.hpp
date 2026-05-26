#pragma once

#include "raylib.h"
#include "box2d.h"

#include <vector>

class Bridge
{
private:

    std::vector<b2Body*> segments;

    float segmentWidth;
    float segmentHeight;

public:

    Bridge(
        b2World& world,
        float x,
        float y
    );

    void Draw();
};