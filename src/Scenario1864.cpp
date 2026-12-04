#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>
#include <cmath>
#include "../include/Scenario1864.hpp"
using namespace std;

void LoadScenario1864(sf::RenderWindow &window)
{
    sf::View camera;
    camera = window.getDefaultView();

    void UpdateSpeed(float currentSpeed, float currentAcceleration);
    bool ProjectileInSea();

    sf::Texture shipTexture;
    sf::Texture TurretTexture;
    sf::Texture OceanTexture;
    sf::Texture CannonballTexture;
    sf::Texture CannonballTexture2;

    double rotation = 0;
    double TurretRotation = 0;
    double ShotRotation = 0;
    double ShotRadians = 0;
    sf::Clock AfterShot;
    sf::Clock frameClock;
    bool hasShot = false;
    bool shotActive = false;

    OceanTexture.setRepeated(true);

    if (!shipTexture.loadFromFile("assets/Scenario1864/BodyUSSMonitor.png"))
    {
        cout << "No funciona la textura." << endl;
        return;
    }

    if (!TurretTexture.loadFromFile("assets/Scenario1864/USSMonitorTurret.png"))
    {
        cout << "No Funciona La Textura" << endl;
        return;
    }

    if (!OceanTexture.loadFromFile("assets/Scenario1864/Sea.png"))
    {
        cout << "No Funciona La Textura" << endl;
        return;
    }

    if (!CannonballTexture.loadFromFile("assets/Scenario1864/CannonballTexture.png"))
    {
        cout << "No Funciona La Textura" << endl;
        return;
    }

    sf::Sprite Turret(TurretTexture);
    Turret.setScale({0.2f, 0.2f});
    const sf::Vector2u turretSize = TurretTexture.getSize();
    Turret.setOrigin({static_cast<float>(turretSize.x) / 2.f, static_cast<float>(turretSize.y) / 2.f});
    Turret.setPosition({735.f, 700.f});

    sf::Sprite ship(shipTexture);
    ship.setScale({0.2f, 0.2f});
    ship.setPosition({700.f, 700.f});
    ship.setOrigin({1700.f, 410.f});

    const sf::Vector2f turretMount = ship.getInverseTransform().transformPoint(Turret.getPosition());

    sf::Sprite Ocean(OceanTexture);
     Ocean.setScale({1.3f, 1.3f});
    Ocean.setTextureRect(sf::IntRect({-5000, -5000}, {10000, 10000}));
    // Ocean.setScale({0.3f, 0.3f});

    sf::Sprite Cannonball(CannonballTexture);
    Cannonball.setScale({0.017f, 0.017f});
    const sf::Vector2u cannonballSize = CannonballTexture.getSize();
    Cannonball.setOrigin({static_cast<float>(cannonballSize.x) / 2.f, static_cast<float>(cannonballSize.y) / 2.f});

    sf::Sprite Cannonball2(CannonballTexture);
    Cannonball2.setScale({0.017f, 0.017f});
    const sf::Vector2u cannonballSize2 = CannonballTexture.getSize();
    Cannonball2.setOrigin({static_cast<float>(cannonballSize2.x) / 2.f, static_cast<float>(cannonballSize2.y) / 2.f});

    // Point is in texture coordinates. These values place the ball at the
    // opening of the cannon barrel in USSMonitorTurret.png.
    const sf::Vector2f cannonMuzzle = {static_cast<float>(turretSize.x) * 0.98f, static_cast<float>(turretSize.y) * 0.605f};
    const sf::Vector2f cannonMuzzle2 = {static_cast<float>(turretSize.x) * 0.98f, static_cast<float>(turretSize.y) * 0.400f};

    while (window.isOpen())
    {
        const float deltaTime = frameClock.restart().asSeconds();
        float properRadians = rotation * ((2 * 3.1415926535) / 360);
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }

            if (const auto *wheel = event->getIf<sf::Event::MouseWheelScrolled>())
            {
                if (wheel->delta > 0)
                {
                    camera.zoom(0.9f);
                }
                if (wheel->delta < 0)
                {
                    camera.zoom(1.1f);
                }
            }
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
        {
            ship.move({cos((properRadians)) * 2, sin((properRadians)) * 2});
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
        {
            ship.move({cos((properRadians)) * -2, sin((properRadians)) * -2});
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
        {
            ship.rotate(sf::degrees(0.2f));
            rotation = rotation + 0.2;
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
        {
            ship.rotate(sf::degrees(-0.2f));
            rotation = rotation - 0.2;
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::E))
        {
            TurretRotation = TurretRotation + 0.2;
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Q))
        {
            TurretRotation = TurretRotation - 0.2;
        }

        Turret.setPosition(ship.getTransform().transformPoint(turretMount));
        Turret.setRotation(sf::degrees(static_cast<float>(rotation + TurretRotation)));

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::F) && (!hasShot || AfterShot.getElapsedTime() >= sf::seconds(7.f)))
        {
            AfterShot.restart();
            hasShot = true;
            shotActive = true;
            ShotRotation = TurretRotation + rotation;
            ShotRadians = ShotRotation * (3.1415926535 / 180.0);
            Cannonball.setPosition(Turret.getTransform().transformPoint(cannonMuzzle));
            Cannonball2.setPosition(Turret.getTransform().transformPoint(cannonMuzzle2));
        }

        window.clear(sf::Color(30, 30, 45));
        window.setView(window.getDefaultView());
        window.setView(camera);
        window.draw(Ocean);
        window.draw(ship);
        window.draw(Turret);

        

        if (shotActive)
        {
            Cannonball.move({static_cast<float>(50.0 * deltaTime * cos(ShotRadians)), static_cast<float>(50.0 * deltaTime * sin(ShotRadians))});
            Cannonball2.move({static_cast<float>(50.0 * deltaTime * cos(ShotRadians)), static_cast<float>(50.0 * deltaTime * sin(ShotRadians))});

            window.draw(Cannonball);
            window.draw(Cannonball2);
        }
        else
        {
            Cannonball2.setPosition(Turret.getTransform().transformPoint(cannonMuzzle2));
            Cannonball.setPosition(Turret.getTransform().transformPoint(cannonMuzzle));
            window.draw(Cannonball);
            window.draw(Cannonball2);
        }
        Cannonball.setRotation(sf::degrees(TurretRotation + rotation));

        camera.setCenter({(ship.getPosition().x), (ship.getPosition().y)});
        window.display();
    }
}
