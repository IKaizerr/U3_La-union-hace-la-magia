#include "Bridge.hpp"

Bridge::Bridge(
    b2World& world,
    float x,
    float y
)
{
    segmentWidth = 80.0f;
    segmentHeight = 20.0f;

    const int segmentCount = 6;

    b2BodyDef leftDef;

    leftDef.type = b2_staticBody;

    leftDef.position.Set(x, y);

    b2Body* previous =
        world.CreateBody(&leftDef);

    for (int i = 0; i < segmentCount; i++)
    {
        b2BodyDef segmentDef;

        segmentDef.type = b2_dynamicBody;

        segmentDef.position.Set(
            x + (i + 1) * segmentWidth,
            y
        );

        b2Body* segment =
            world.CreateBody(&segmentDef);

        b2PolygonShape shape;

        shape.SetAsBox(
            segmentWidth / 2.0f,
            segmentHeight / 2.0f
        );

        b2FixtureDef fixture;

        fixture.shape = &shape;
        fixture.density = 1.0f;
        fixture.friction = 0.5f;

        segment->CreateFixture(&fixture);

        segments.push_back(segment);

        // Revolute Joint

        b2RevoluteJointDef jointDef;

        jointDef.Initialize(
            previous,
            segment,
            b2Vec2(
                x + i * segmentWidth + segmentWidth / 2.0f,
                y
            )
        );

        world.CreateJoint(&jointDef);

        previous = segment;
    }

    b2BodyDef rightDef;

    rightDef.type = b2_staticBody;

    rightDef.position.Set(
        x + (segmentCount + 1) * segmentWidth,
        y
    );

    b2Body* rightSupport =
        world.CreateBody(&rightDef);

    b2RevoluteJointDef finalJoint;

    finalJoint.Initialize(
        previous,
        rightSupport,
        b2Vec2(
            x + segmentCount * segmentWidth + segmentWidth / 2.0f,
            y
        )
    );

    world.CreateJoint(&finalJoint);
}

void Bridge::Draw()
{
    for (auto segment : segments)
    {
        b2Vec2 pos =
            segment->GetPosition();

        Rectangle rect =
        {
            pos.x,
            pos.y,
            segmentWidth,
            segmentHeight
        };

        Vector2 origin =
        {
            segmentWidth / 2.0f,
            segmentHeight / 2.0f
        };

        DrawRectanglePro(
            rect,
            origin,
            segment->GetAngle() * RAD2DEG,
            BROWN
        );

        DrawRectangleLinesEx(
            Rectangle{
                pos.x - segmentWidth / 2.0f,
                pos.y - segmentHeight / 2.0f,
                segmentWidth,
                segmentHeight
            },
            2,
            DARKBROWN
        );
    }
}