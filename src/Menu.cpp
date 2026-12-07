#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>
#include <random>
#include "../include/Menu.hpp"
#include "../include/ChooseScenario.hpp"

using namespace std;

void LoadMenu(sf::RenderWindow &window)
{
    random_device rd;
    mt19937 generator(rd());
    uniform_int_distribution<int> distribution(4, 6);
    int wallpaperNumber = distribution(generator);

    string wallpaperPath;
    string Language = "AS";

    switch (wallpaperNumber)
    {
    case 4:
        wallpaperPath = "assets/Wallpapers/Wallpaper4.jpg";
        break;
    case 5:
        wallpaperPath = "assets/Wallpapers/Wallpaper6.jpg";
        break;
    case 6:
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
        cout << "No se pudo cargar el MenuBase." << endl;
        return;
    }

    sf::Texture PlayButtonTexture;
    string playButtonPath = "assets/PlayButton" + Language + ".png";
    if (!PlayButtonTexture.loadFromFile(playButtonPath))
    {
        cout << "No se pudo cargar el PlayButton." << endl;
        return;
    }

    sf::Texture PlayButtonPressedTexture;
    string playButtonPressedPath = "assets/PlayButtonPressed" + Language + ".png";
    if (!PlayButtonPressedTexture.loadFromFile(playButtonPressedPath))
    {
        cout << "No se pudo cargar el PlayButtonPressed." << endl;
        return;
    }

    sf::Texture ExitButtonTexture;
    string ExitButtonPath = "assets/ExitButton" + Language + ".png";
    if (!ExitButtonTexture.loadFromFile(ExitButtonPath))
    {
        cout << "No se pudo cargar el ExitButton." << endl;
        return;
    }

    sf::Texture ExitButtonPressedTexture;
    string ExitButtonPressedPath = "assets/ExitButtonPressed" + Language + ".png";
    if (!ExitButtonPressedTexture.loadFromFile(ExitButtonPressedPath))
    {
        cout << "No se pudo cargar el ExitButtonPressed." << endl;
        return;
    }

    sf::Texture LanguageButtonTexture;
    string LanguageButtonPath = "assets/Language" + Language + ".png";
    if (!LanguageButtonTexture.loadFromFile(LanguageButtonPath))
    {
        cout << "No se pudo cargar el LanguageButton." << endl;
        return;
    }

    sf::Texture BackButtonTexture;
    string BackButtonPath = "assets/BackButton" + Language + ".png";
    if (!BackButtonTexture.loadFromFile(BackButtonPath))
    {
        cout << "No se pudo cargar el BackButton." << endl;
        return;
    }

    sf::Sprite MenuBase(MenuBaseTexture);
    sf::Sprite sprite(texture);
    sf::Sprite PlayButton(PlayButtonTexture);
    sf::Sprite PlayButtonPressed(PlayButtonPressedTexture);
    sf::Sprite LanguageButton(LanguageButtonTexture);
    sf::Sprite ExitButton(ExitButtonTexture);
    sf::Sprite ExitButtonPressed(ExitButtonPressedTexture);
    sf::Sprite LanguageDropdown(MenuBaseTexture);
    sf::Sprite BackButton(BackButtonTexture);

    const sf::Vector2u wallpaperSize = texture.getSize();
    const sf::Vector2u windowSize = window.getSize();
    sprite.setScale({static_cast<float>(windowSize.x) / static_cast<float>(wallpaperSize.x),
                     static_cast<float>(windowSize.y) / static_cast<float>(wallpaperSize.y)});

    MenuBase.setScale({0.5f, 0.5f});
    MenuBase.setPosition({480.f, 270.f});

    PlayButton.setScale({0.3f, 0.3f});
    PlayButton.setPosition({714.f, 300.f});

    ExitButton.setScale({0.288, 0.288});
    ExitButton.setPosition({716, 400});

    ExitButtonPressed.setScale({0.284, 0.284});
    ExitButtonPressed.setPosition({716, 400});

    LanguageDropdown.setScale({0.31, 0.3});
    LanguageDropdown.setPosition({1350, 550});

    PlayButtonPressed.setScale({0.3, 0.3});
    PlayButtonPressed.setPosition({714, 300});

    LanguageButton.setScale({0.2, 0.2});
    LanguageButton.setPosition({1475, 915});

    BackButton.setScale({0.14, 0.14});
    BackButton.setPosition({1515, 570});

    sf::Clock delayClock;
    bool drawDropdown = false;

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

            if (delayClock.getElapsedTime() >= sf::seconds(0.5f))
            {

                if (const auto *mousePressed = event->getIf<sf::Event::MouseButtonPressed>())
                {
                    sf::Vector2f mousePosition = window.mapPixelToCoords(sf::Mouse::getPosition(window));
                    bool isHoveringDropdown = LanguageButton.getGlobalBounds().contains(mousePosition);

                    if (isHoveringDropdown == true)
                    {
                        drawDropdown = true;
                    }
                }
                if (const auto *mousePressed = event->getIf<sf::Event::MouseButtonPressed>())
                {
                    sf::Vector2f mousePosition = window.mapPixelToCoords(sf::Mouse::getPosition(window));
                    bool isHoveringExit = ExitButton.getGlobalBounds().contains(mousePosition);

                    if (isHoveringExit == true)
                    {
                        window.close();
                        return;
                    }
                }
                if (const auto *mousePressed = event->getIf<sf::Event::MouseButtonPressed>())
                {
                    sf::Vector2f mousePosition = window.mapPixelToCoords(sf::Mouse::getPosition(window));
                    bool isHoveringPlay = PlayButton.getGlobalBounds().contains(mousePosition);

                    if (isHoveringPlay == true)
                    {
                        ChooseScenario(window);
                    }
                }

                if (const auto *mousePressed = event->getIf<sf::Event::MouseButtonPressed>())
                {
                    sf::Vector2f mousePosition = window.mapPixelToCoords(sf::Mouse::getPosition(window));
                    bool isHoveringBackButton = BackButton.getGlobalBounds().contains(mousePosition);

                    if (isHoveringBackButton == true)
                    {
                        drawDropdown = false;
                    }
                }
            }
        }
        sf::Vector2f mousePosition = window.mapPixelToCoords(sf::Mouse::getPosition(window));

        bool isHovering = PlayButton.getGlobalBounds().contains(mousePosition);
        bool isHoveringLanguage = LanguageButton.getGlobalBounds().contains(mousePosition);
        bool isHoveringExit = ExitButton.getGlobalBounds().contains(mousePosition);
        bool isHoveringBackButton = BackButton.getGlobalBounds().contains(mousePosition);

        if (exitMenu == true)
            return;

        window.clear(sf::Color(30, 30, 45));
        window.setView(window.getDefaultView());
        window.draw(sprite);
        window.draw(MenuBase);
        if (drawDropdown == true)
        {
            window.draw(LanguageDropdown);
            if (isHoveringBackButton == true)
            {
                BackButton.setColor(sf::Color(190, 190, 190));
            }
            else
            {
                BackButton.setColor(sf::Color::White);
            }
            window.draw(BackButton);
        }

        if (isHovering == true)
        {
            window.draw(PlayButtonPressed);
            PlayButtonPressed.setColor(sf::Color(210, 210, 210));
        }
        else
        {
            window.draw(PlayButton);
            PlayButtonPressed.setColor(sf::Color::White);
        }
        if (isHoveringLanguage == true)
        {
            window.draw(LanguageButton);
            LanguageButton.setColor(sf::Color(210, 210, 210));
        }
        else
        {
            window.draw(LanguageButton);
            LanguageButton.setColor(sf::Color::White);
        }
        if (isHoveringExit == true)
        {
            window.draw(ExitButtonPressed);
            ExitButtonPressed.setColor(sf::Color(170, 170, 170));
        }
        else
        {
            window.draw(ExitButton);
            ExitButtonPressed.setColor(sf::Color(210, 210, 210));
        }
        window.display();
    }
}
