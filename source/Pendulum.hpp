#pragma once

#include "raylib.h"
#include "box2d.h"

class Pendulum
{
private:

    b2Body* support;

    b2Body* pendulum;

public:

    Pendulum(
        b2World& world,
        float x,
        float y
    );

    void Draw();
};