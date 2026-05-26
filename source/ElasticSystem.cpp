#include "ElasticSystem.hpp"

ElasticSystem::ElasticSystem(
    b2World& world,
    float x,
    float y
)
{

    // Soporte

    b2BodyDef supportDef;

    supportDef.type = b2_staticBody;

    supportDef.position.Set(x, y);

    support = world.CreateBody(&supportDef);

    b2PolygonShape supportShape;

    supportShape.SetAsBox(20, 20);

    support->CreateFixture(&supportShape, 0.0f);


    // Caja

    b2BodyDef boxDef;

    boxDef.type = b2_dynamicBody;

    boxDef.position.Set(x, y + 180);

    box = world.CreateBody(&boxDef);

    b2PolygonShape boxShape;

    boxShape.SetAsBox(30, 30);

    b2FixtureDef fixture;

    fixture.shape = &boxShape;
    fixture.density = 1.0f;
    fixture.friction = 0.4f;

    box->CreateFixture(&fixture);


    // Distance Joint

    b2DistanceJointDef jointDef;

    jointDef.Initialize(
        support,
        box,
        support->GetWorldCenter(),
        box->GetWorldCenter()
    );

    jointDef.length = 180.0f;

    jointDef.stiffness = 4.0f;

    jointDef.damping = 0.5f;

    world.CreateJoint(&jointDef);


    // Impulso inicial

    box->ApplyLinearImpulseToCenter(
        b2Vec2(150000.0f, 0.0f),
        true
    );
}

void ElasticSystem::Draw()
{
    b2Vec2 supportPos =
        support->GetPosition();

    b2Vec2 boxPos =
        box->GetPosition();


    // Resorte visual

    DrawLine(
        supportPos.x,
        supportPos.y,
        boxPos.x,
        boxPos.y,
        SKYBLUE
    );

    // Soporte

    DrawRectangle(
        supportPos.x - 20,
        supportPos.y - 20,
        40,
        40,
        DARKGRAY
    );


    // Caja

    Rectangle rect =
    {
        boxPos.x,
        boxPos.y,
        60,
        60
    };

    Vector2 origin =
    {
        30,
        30
    };

    DrawRectanglePro(
        rect,
        origin,
        box->GetAngle() * RAD2DEG,
        GREEN
    );

    DrawRectangleLinesEx(
        Rectangle{
            boxPos.x - 30,
            boxPos.y - 30,
            60,
            60
        },
        2,
        DARKGREEN
    );
}