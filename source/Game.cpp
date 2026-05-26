#include "Game.hpp"

Game::Game()
    : world(b2Vec2(0.0f, 9.8f))
{
    background = { 110, 100, 215, 255 };

    ground = nullptr;

    pendulum = nullptr;

    bridge = nullptr;

    elastic = nullptr;
}

Game::~Game()
{
    delete ground;

    delete pendulum;

    delete bridge;

    delete elastic;

    CloseWindow();
}

void Game::Initialize()
{
    InitWindow(
        screenWidth,
        screenHeight,
        "Laboratorio Mecanico de Mavix"
    );

    SetTargetFPS(60);

    ground = new Ground(
        world,
        screenWidth,
        screenHeight
    );


    // Sistema elastico

    elastic = new ElasticSystem(
        world,
        180,
        150
    );


    // Puente colgante

    bridge = new Bridge(
        world,
        350,
        420
    );


    // Pendulo

    pendulum = new Pendulum(
        world,
        980,
        120
    );
}

void Game::Update()
{
    world.Step(1.0f / 60.0f, 8, 3);
}

void Game::Draw()
{
    BeginDrawing();

    ClearBackground(background);

    ground->Draw();

    elastic->Draw();

    bridge->Draw();

    pendulum->Draw();


    // UI

    DrawRectangle(
        240,
        20,
        720,
        90,
        Fade(BLACK, 0.25f)
    );

    DrawText(
        "Laboratorio Mecanico de Mavix",
        315,
        35,
        34,
        RAYWHITE
    );

    DrawText(
        "Revolute Joint + Distance Joint",
        350,
        75,
        22,
        YELLOW
    );

    DrawText(
        "Sistema elastico - Puente colgante - Pendulo",
        20,
        660,
        20,
        RAYWHITE
    );

    EndDrawing();
}

void Game::Run()
{
    Initialize();

    while (!WindowShouldClose())
    {
        Update();

        Draw();
    }
}