#include "Ground.hpp"

Ground::Ground(
    b2World& world,
    int width,
    int height
)
{
    screenWidth = width;
    screenHeight = height;

    b2BodyDef groundDef;

    groundDef.type = b2_staticBody;

    groundDef.position.Set(
        screenWidth / 2.0f,
        screenHeight - 40.0f
    );

    body = world.CreateBody(&groundDef);

    b2PolygonShape shape;

    shape.SetAsBox(
        screenWidth / 2.0f,
        20.0f
    );

    body->CreateFixture(&shape, 0.0f);
}

void Ground::Draw()
{
    DrawRectangle(
        0,
        screenHeight - 60,
        screenWidth,
        40,
        Fade(DARKGREEN, 0.7f)
    );
}