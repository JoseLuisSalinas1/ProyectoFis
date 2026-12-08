#include <SFML/Graphics.hpp>
#include <iostream>
#include <random>
#include "../include/Wallpaper.hpp"
using namespace std;

void LoadRandomWallpaper(sf::RenderWindow &window)
{
    random_device rd;
    mt19937 generator(rd());
    uniform_int_distribution<int> distribution(1, 4);
    int wallpaperNumber = distribution(generator);

    const char *wallpaperPath = nullptr;
    switch (wallpaperNumber)
    {
    case 1:
        wallpaperPath = "assets/Wallpapers/Wallpaper1.png";
        break;
    case 2:
        wallpaperPath = "assets/Wallpapers/Wallpaper2.jpg";
        break;
    case 3:
        wallpaperPath = "assets/Wallpapers/Wallpaper3.png";
        break;
    case 4:
        wallpaperPath = "assets/Wallpapers/Wallpaper4.jpg";
        break;
    }

    sf::Texture texture;
    if (!wallpaperPath || !texture.loadFromFile(wallpaperPath))
    {
        cout << "No se pudo cargar el wallpaper." << endl;
        return;
    }

    sf::Sprite sprite(texture);
    const sf::Vector2u wallpaperSize = texture.getSize();
    const sf::Vector2u windowSize = window.getSize();
    sprite.setScale({static_cast<float>(windowSize.x) / static_cast<float>(wallpaperSize.x),
                     static_cast<float>(windowSize.y) / static_cast<float>(wallpaperSize.y)});

    while (window.isOpen())
    {
        bool exitWallpaper = false;

        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
                return;
            }

            if (const auto *keyPressed = event->getIf<sf::Event::KeyPressed>())
            {
                if (keyPressed->code == sf::Keyboard::Key::Space)
                    exitWallpaper = true;
            }
        }

        if (exitWallpaper)
        {
            return;
        }
        window.clear(sf::Color(30, 30, 45));
        window.setView(window.getDefaultView());
        window.draw(sprite);
        window.display();
    }
}
