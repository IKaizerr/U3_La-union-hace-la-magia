#pragma once

#include "raylib.h"
#include "box2d.h"

#include "Ground.hpp"
#include "Pendulum.hpp"
#include "Bridge.hpp"
#include "ElasticSystem.hpp"

class Game
{
private:

    const int screenWidth = 1200;
    const int screenHeight = 700;

    b2World world;

    Ground* ground;

    Pendulum* pendulum;

    Bridge* bridge;

    ElasticSystem* elastic;

    Color background;

public:

    Game();

    ~Game();

    void Initialize();

    void Update();

    void Draw();

    void Run();
};