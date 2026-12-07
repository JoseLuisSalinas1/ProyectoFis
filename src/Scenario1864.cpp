#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>
#include <cmath>
#include "../include/Scenario1864.hpp"
using namespace std;

// Variables.

struct ship
{
    sf::Vector2f position{700.f, 700.f};
    float speed = 0.f;
    sf::Vector2f direction{1.f, 0.f};
    double rotation = 0.0;
    std::size_t speedOrderIndex = 4;
    string speedOrder = "Stop";
};

struct Cannonball
{
    double height = 1.8;
    double speed = 341;
    bool active = false;
    sf::Clock CannonClock;
    double PixelsToMetersFactor = 12.435;
    double CannonNotDoingWhatItsSupposedTo = 0.7;
};

const array<string, 9> speedOrders{
    "Full Astern",
    "Half Astern",
    "Slow Astern",
    "Dead Slow Astern",
    "Stop",
    "Dead Slow Ahead",
    "Slow Ahead",
    "Half Ahead",
    "Full Ahead"};

void CheckIfCannonballInSea(bool &shotActive, const Cannonball &cannonball)
{
    double altura = cannonball.height;
    double velocidad = cannonball.speed / cannonball.PixelsToMetersFactor;
    double angulo = 20;
    double tiempo = cannonball.CannonClock.getElapsedTime().asSeconds();
    double gravedad = 9.81;
    double radianes;
    double velocidadY;
    double posicionY;

    radianes = angulo * 3.14159265 / 180;
    velocidadY = velocidad * sin(radianes);
    posicionY = altura + velocidadY * tiempo - 0.5 * gravedad * tiempo * tiempo;

    if (posicionY <= 0)
    {
        shotActive = false;
    }

    return;
}

// Cuerpo Principal.

void LoadScenario1864(sf::RenderWindow &window)
{
    sf::View camera;
    camera = window.getDefaultView();

    ship USSMonitor;
    Cannonball Cannnonball1;
    Cannonball Cannnonball2;

    void UpdateSpeed(float currentSpeed, float currentAcceleration);
    bool ProjectileInSea();

    sf::Texture shipTexture;
    sf::Texture TurretTexture;
    sf::Texture OceanTexture;
    sf::Texture CannonballTexture;
    sf::Texture CannonballTexture2;
    sf::Texture HelmTexture;
    sf::Texture BackButtonTexture;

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

    if (!HelmTexture.loadFromFile("assets/Scenario1864/Helm.png"))
    {
        cout << "No funciona la textura." << endl;
        return;
    }

    if (!BackButtonTexture.loadFromFile("assets/Scenario1864/BackButton2.png"))
    {
        cout << "No funciona la textura." << endl;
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
    Ocean.setPosition({-50000, -50000});
    Ocean.setTextureRect(sf::IntRect({-50000, -50000}, {100000, 100000}));
    // Ocean.setScale({0.3f, 0.3f});

    sf::Sprite Cannonball(CannonballTexture);
    Cannonball.setScale({0.017f, 0.017f});
    const sf::Vector2u cannonballSize = CannonballTexture.getSize();
    Cannonball.setOrigin({static_cast<float>(cannonballSize.x) / 2, static_cast<float>(cannonballSize.y) / 2});

    sf::Sprite Cannonball2(CannonballTexture);
    Cannonball2.setScale({0.017f, 0.017f});
    const sf::Vector2u cannonballSize2 = CannonballTexture.getSize();
    Cannonball2.setOrigin({static_cast<float>(cannonballSize2.x) / 2, static_cast<float>(cannonballSize2.y) / 2});

    sf::Sprite Helm(HelmTexture);
    Helm.setScale({0.7f, 0.7f});
    Helm.setPosition({960.f, 850.f});
    const sf::Vector2u helmSize = HelmTexture.getSize();
    Helm.setOrigin({static_cast<float>(helmSize.x) / 2, static_cast<float>(helmSize.y) / 2});

    sf::Sprite BackButton2(BackButtonTexture);
    BackButton2.setScale({0.12, 0.12});
    BackButton2.setPosition({30, 30});

    const sf::Vector2f cannonMuzzle = {static_cast<float>(turretSize.x) * 0.98, static_cast<float>(turretSize.y) * 0.605};
    const sf::Vector2f cannonMuzzle2 = {static_cast<float>(turretSize.x) * 0.98, static_cast<float>(turretSize.y) * 0.400};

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
            if (const auto *key = event->getIf<sf::Event::KeyPressed>())
            {
                if (key->code == sf::Keyboard::Key::W && USSMonitor.speedOrderIndex < speedOrders.size() - 1)
                {
                    ++USSMonitor.speedOrderIndex;
                    USSMonitor.speedOrder = speedOrders[USSMonitor.speedOrderIndex];
                    USSMonitor.speed = (static_cast<float>(USSMonitor.speedOrderIndex) - 4) * 0.5;
                }
                else if (key->code == sf::Keyboard::Key::S && USSMonitor.speedOrderIndex > 0)
                {
                    --USSMonitor.speedOrderIndex;
                    USSMonitor.speedOrder = speedOrders[USSMonitor.speedOrderIndex];
                    USSMonitor.speed = (static_cast<float>(USSMonitor.speedOrderIndex) - 4) * 0.5;
                }
            }
            if (const auto *mousePressed = event->getIf<sf::Event::MouseButtonPressed>())
            {
                sf::Vector2f mousePosition = window.mapPixelToCoords(sf::Mouse::getPosition(window));
                bool isHoveringBackButton = BackButton2.getGlobalBounds().contains(mousePosition);

                if (isHoveringBackButton == true)
                {
                    return;
                }
            }
        }

        ship.move({cos((properRadians)) * USSMonitor.speed, sin((properRadians)) * USSMonitor.speed});

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
        {
            ship.rotate(sf::degrees(0.2));
            rotation = rotation + 0.2;
            Helm.rotate(sf::degrees(-1));
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
        {
            ship.rotate(sf::degrees(-0.2));
            rotation = rotation - 0.2;
            Helm.rotate(sf::degrees(1));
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
            Cannnonball1.CannonClock.restart();
            Cannnonball2.CannonClock.restart();
        }

        sf::Vector2f mousePosition = window.mapPixelToCoords(sf::Mouse::getPosition(window));

        bool isHovering = BackButton2.getGlobalBounds().contains(mousePosition);

        window.clear(sf::Color(30, 30, 45));
        window.setView(window.getDefaultView());
        window.setView(camera);
        window.draw(Ocean);
        window.draw(ship);
        window.draw(Turret);

        if (shotActive)
        {
            Cannonball.move({static_cast<float>(Cannnonball1.speed / Cannnonball1.CannonNotDoingWhatItsSupposedTo * deltaTime * cos(ShotRadians)), static_cast<float>(Cannnonball1.speed / Cannnonball1.CannonNotDoingWhatItsSupposedTo * deltaTime * sin(ShotRadians))});
            Cannonball2.move({static_cast<float>(Cannnonball2.speed / Cannnonball2.CannonNotDoingWhatItsSupposedTo * deltaTime * cos(ShotRadians)), static_cast<float>(Cannnonball2.speed / Cannnonball2.CannonNotDoingWhatItsSupposedTo * deltaTime * sin(ShotRadians))});
            CheckIfCannonballInSea(shotActive, Cannnonball1);
            CheckIfCannonballInSea(shotActive, Cannnonball2);
            window.draw(Cannonball);
            window.draw(Cannonball2);
        }
        else
        {
            Cannonball2.setPosition(Turret.getTransform().transformPoint(cannonMuzzle2));
            Cannonball.setPosition(Turret.getTransform().transformPoint(cannonMuzzle));
        }
        Cannonball.setRotation(sf::degrees(TurretRotation + rotation));

        camera.setCenter({(ship.getPosition().x), (ship.getPosition().y)});
        window.setView(window.getDefaultView());
        window.draw(Helm);
        if (isHovering == true)
        {
            window.draw(BackButton2);
            BackButton2.setColor(sf::Color(210, 210, 210));
        }
        else
        {
            window.draw(BackButton2);
            BackButton2.setColor(sf::Color::White);
        }
        window.display();
    }
    return;
}