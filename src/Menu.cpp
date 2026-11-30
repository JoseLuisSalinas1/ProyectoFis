#include <SFML/Graphics.hpp>
#include <iostream>
#include <random>
#include "../include/Menu.hpp"
using namespace std;

void LoadMenu(sf::RenderWindow &window)
{
    random_device rd;
    mt19937 generator(rd());
    uniform_int_distribution<int> distribution(4, 7);
    int wallpaperNumber = distribution(generator);

    string wallpaperPath;
    string Language = "AS";

    switch (wallpaperNumber)
    {
    case 4:
        wallpaperPath = "assets/Wallpapers/Wallpaper4.jpg";
        break;
    case 5:
        wallpaperPath = "assets/Wallpapers/Wallpaper5.png";
        break;
    case 6:
        wallpaperPath = "assets/Wallpapers/Wallpaper6.jpg";
        break;
    case 7:
        wallpaperPath = "assets/Wallpapers/Wallpaper7.jpg";
        break;
    }

    sf::Texture texture;
    if (!texture.loadFromFile(wallpaperPath))
    {
        cout << "No se pudo cargar el wallpaper." << endl;
        return;
    }

    sf::Texture MenuBaseTexture;
    if (!MenuBaseTexture.loadFromFile("assets/Menu.png"))
    {
        cout << "No se pudo cargar el wallpaper." << endl;
        return;
    }

    sf::Texture PlayButtonTexture;
    string playButtonPath = "assets/PlayButton" + Language + ".png";
    if (!PlayButtonTexture.loadFromFile(playButtonPath))
    {
        cout << "No se pudo cargar el wallpaper." << endl;
        return;
    }

    sf::Texture PlayButtonPressedTexture;
    string playButtonPressedPath = "assets/PlayButtonPressed" + Language + ".png";
    if (!PlayButtonPressedTexture.loadFromFile(playButtonPressedPath))
    {
        cout << "No se pudo cargar el wallpaper." << endl;
        return;
    }

    sf::Sprite MenuBase(MenuBaseTexture);
    sf::Sprite sprite(texture);
    sf::Sprite PlayButton(PlayButtonTexture);
    sf::Sprite PlayButtonPressed(PlayButtonPressedTexture);

    const sf::Vector2u wallpaperSize = texture.getSize();
    const sf::Vector2u windowSize = window.getSize();
    sprite.setScale({static_cast<float>(windowSize.x) / static_cast<float>(wallpaperSize.x),
                     static_cast<float>(windowSize.y) / static_cast<float>(wallpaperSize.y)});
    MenuBase.setScale({0.5f, 0.5f});
    MenuBase.setPosition({480.f, 270.f});

    PlayButton.setScale({0.3f, 0.3f});
    PlayButton.setPosition({714.f, 300.f});

    PlayButtonPressed.setScale({0.3f, 0.3f});
    PlayButtonPressed.setPosition({714.f, 300.f});

    sf::Clock delayClock;

    while (window.isOpen())
    {
        bool exitMenu = false;

        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
                return;
            }

            if (delayClock.getElapsedTime() >= sf::seconds(1.f))
            {
                if (const auto *keyPressed =
                        event->getIf<sf::Event::KeyPressed>())
                {
                    if (keyPressed->code == sf::Keyboard::Key::Space)
                        exitMenu = true;
                }
            }
        }
        sf::Vector2f mousePosition = window.mapPixelToCoords(sf::Mouse::getPosition(window));

        bool isHovering = PlayButton.getGlobalBounds().contains(mousePosition);

        if (exitMenu == true)
            return;

        window.clear(sf::Color(30, 30, 45));
        window.setView(window.getDefaultView());
        window.draw(sprite);
        window.draw(MenuBase);
        if (isHovering == true)
        {
            window.draw(PlayButtonPressed);
        }
        else
        {
            window.draw(PlayButton);
        }
        window.display();
    }
}
