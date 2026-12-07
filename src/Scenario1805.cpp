
/*struct ship
{
    sf::Vector2f position{700.f, 700.f};
    float speed = 0.f;
    sf::Vector2f direction{1.f, 0.f};
    double rotation = 0.0;
    std::size_t speedOrderIndex = 4;
    string speedOrder = "Stop";
};

namespace
{
    struct CannonballFlight
    {
        sf::Vector2f launchPosition;
        double horizontalPositionMeters = 0.0;
        double heightMeters = cannonballInitialHeightMeters;
        double velocityX = 0.0;
        double velocityY = 0.0;
        bool active = false;
        bool justLaunched = false;
    };

    void LaunchCannonball(CannonballFlight &flight, sf::Vector2f position, double screenAngleRadians)
    {
        flight = {};
        flight.launchPosition = position;
        flight.heightMeters = cannonballInitialHeightMeters;

        const double launchAngleRadians = -screenAngleRadians;
        flight.velocityX = cannonballInitialSpeedMetersPerSecond * cos(launchAngleRadians);
        flight.velocityY = cannonballInitialSpeedMetersPerSecond * sin(launchAngleRadians);
        flight.active = true;
        flight.justLaunched = true;
    }

    bool UpdateCannonball(CannonballFlight &flight, sf::Sprite &sprite, float deltaTime)
    {
        if (!flight.active)
        {
            return false;
        }

        if (flight.justLaunched)
        {
            // The previous frame's elapsed time predates this launch.
            flight.justLaunched = false;
            sprite.setPosition(flight.launchPosition);
            return true;
        }

        const double timeStep = deltaTime;
        if (timeStep <= 0.0)
        {
            return true;
        }

        flight.velocityY -= gravity * timeStep;

        const double dragMultiplier = std::pow(cannonballAirResistanceMultiplierPerSecond, timeStep);
        flight.velocityX *= dragMultiplier;
        flight.velocityY *= dragMultiplier;

        flight.horizontalPositionMeters += flight.velocityX * timeStep;
        flight.heightMeters += flight.velocityY * timeStep;

        if (flight.heightMeters <= 0.0)
        {
            flight.heightMeters = 0.0;
            flight.active = false;
            return false;
        }

        sprite.setPosition({
            flight.launchPosition.x + static_cast<float>(flight.horizontalPositionMeters * pixelsPerMeter),
            flight.launchPosition.y - static_cast<float>((flight.heightMeters - cannonballInitialHeightMeters) * pixelsPerMeter)});
        return true;
    }
}
    void UpdateSpeed(float currentSpeed, float currentAcceleration);

    ship shipState;

    double TurretRotation = 0;
    double ShotRotation = 0;
    double ShotRadians = 0;
    sf::Clock AfterShot;
    bool hasShot = false;
    CannonballFlight cannonballFlight;
    CannonballFlight cannonball2Flight;

    OceanTexture.setRepeated(true);


    // Point is in texture coordinates. These values place the ball at the
    // opening of the cannon barrel in USSMonitorTurret.png.
    const sf::Vector2f cannonMuzzle = {static_cast<float>(turretSize.x) * 0.98f, static_cast<float>(turretSize.y) * 0.605f};
    const sf::Vector2f cannonMuzzle2 = {static_cast<float>(turretSize.x) * 0.98f, static_cast<float>(turretSize.y) * 0.400f};

    sf::Clock frameClock;
    while (window.isOpen())
    {
        const float deltaTime = frameClock.restart().asSeconds();
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }


            if (const auto *key = event->getIf<sf::Event::KeyPressed>())
            {
                if (key->code == sf::Keyboard::Key::X && shipState.speedOrderIndex < speedOrders.size() - 1)
                {
                    ++shipState.speedOrderIndex;
                    shipState.speedOrder = speedOrders[shipState.speedOrderIndex];
                    shipState.speed = (static_cast<float>(shipState.speedOrderIndex) - 4.f) * 0.5f;
                }
                else if (key->code == sf::Keyboard::Key::Y && shipState.speedOrderIndex > 0)
                {
                    --shipState.speedOrderIndex;
                    shipState.speedOrder = speedOrders[shipState.speedOrderIndex];
                    shipState.speed = (static_cast<float>(shipState.speedOrderIndex) - 4.f) * 0.5f;
                }
            }
        }

        const double properRadians = shipState.rotation * ((2 * 3.1415926535) / 360);
        shipState.direction = {static_cast<float>(cos(properRadians)), static_cast<float>(sin(properRadians))};
        shipState.position += shipState.direction * (shipState.speed * deltaTime * 60.f);
        shipSprite.setPosition(shipState.position);


        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::F) && (!hasShot || AfterShot.getElapsedTime() >= sf::seconds(7.f)))
        {
            AfterShot.restart();
            hasShot = true;
            ShotRotation = TurretRotation + shipState.rotation;
            ShotRadians = ShotRotation * (3.1415926535 / 180.0);
            Cannonball.setPosition(Turret.getTransform().transformPoint(cannonMuzzle));
            Cannonball2.setPosition(Turret.getTransform().transformPoint(cannonMuzzle2));
            LaunchCannonball(cannonballFlight, Cannonball.getPosition(), ShotRadians);
            LaunchCannonball(cannonball2Flight, Cannonball2.getPosition(), ShotRadians);
        }

        window.clear(sf::Color(30, 30, 45));
        window.setView(window.getDefaultView());
        window.setView(camera);
        window.draw(Ocean);
        window.draw(shipSprite);
        window.draw(Turret);

        const bool cannonballAboveSea = UpdateCannonball(cannonballFlight, Cannonball, deltaTime);
        const bool cannonball2AboveSea = UpdateCannonball(cannonball2Flight, Cannonball2, deltaTime);
        if (cannonballAboveSea)
        {
            window.draw(Cannonball);
        }

        if (cannonball2AboveSea)
        {
            window.draw(Cannonball2);
        }

        if (!hasShot)
        {
            Cannonball2.setPosition(Turret.getTransform().transformPoint(cannonMuzzle2));
            Cannonball.setPosition(Turret.getTransform().transformPoint(cannonMuzzle));
            window.draw(Cannonball);
            window.draw(Cannonball2);
        }
        Cannonball.setRotation(sf::degrees(TurretRotation + shipState.rotation));

        camera.setCenter({(shipSprite.getPosition().x), (shipSprite.getPosition().y)});
        window.display();
    }
}
*/