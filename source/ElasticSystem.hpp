#pragma once

#include "raylib.h"
#include "box2d.h"

class ElasticSystem
{
private:

    b2Body* support;

    b2Body* box;

public:

    ElasticSystem(
        b2World& world,
        float x,
        float y
    );

    void Draw();
};