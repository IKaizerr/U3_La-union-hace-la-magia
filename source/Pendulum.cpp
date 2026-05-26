#include "Pendulum.hpp"

Pendulum::Pendulum(
    b2World& world,
    float x,
    float y
)
{

    // Soporte fijo

    b2BodyDef supportDef;

    supportDef.type = b2_staticBody;

    supportDef.position.Set(x, y);

    support = world.CreateBody(&supportDef);

    b2PolygonShape supportShape;

    supportShape.SetAsBox(20.0f, 20.0f);

    support->CreateFixture(&supportShape, 0.0f);


    // Pendulo

    b2BodyDef pendulumDef;

    pendulumDef.type = b2_dynamicBody;

    pendulumDef.position.Set(x, y + 150);

    pendulum = world.CreateBody(&pendulumDef);

    b2PolygonShape pendulumShape;

    pendulumShape.SetAsBox(15.0f, 120.0f);

    b2FixtureDef fixture;

    fixture.shape = &pendulumShape;
    fixture.density = 1.0f;
    fixture.friction = 0.3f;

    pendulum->CreateFixture(&fixture);


    // Revolute Joint

    b2RevoluteJointDef revoluteDef;

    revoluteDef.Initialize(
        support,
        pendulum,
        b2Vec2(x, y + 20)
    );

    world.CreateJoint(&revoluteDef);


    // Impulso inicial

    pendulum->ApplyAngularImpulse(
        15000000.0f,
        true
    );
}

void Pendulum::Draw()
{

    // Dibujar soporte

    b2Vec2 supportPos =
        support->GetPosition();

    DrawRectangle(
        supportPos.x - 20,
        supportPos.y - 20,
        40,
        40,
        GRAY
    );


    // Dibujar pendulo

    b2Vec2 pos =
        pendulum->GetPosition();

    Rectangle rect =
    {
        pos.x,
        pos.y,
        30,
        240
    };

    Vector2 origin =
    {
        15,
        120
    };

    DrawRectanglePro(
        rect,
        origin,
        pendulum->GetAngle() * RAD2DEG,
        RED
    );


    // Punto del joint

    DrawCircle(
        supportPos.x,
        supportPos.y + 20,
        8,
        YELLOW
    );
}