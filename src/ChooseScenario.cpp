#include <SFML/Graphics.hpp>
#include <iostream>
#include "../include/ChooseScenario.hpp"
#include "../include/Menu.hpp"
#include "../include/Scenario1864.hpp"
using namespace std;

void ChooseScenario(sf::RenderWindow &window)
{
    string Language = "AS";

    sf::Texture BackgroundTexture;
    if (!BackgroundTexture.loadFromFile("assets/ChooseScenarioBackground.jpg"))
    {
        cout << "No se pudo cargar el wallpaper." << endl;
        return;
    }

    sf::Texture ReturnTexture;
    string ReturnPath = "assets/BackButton" + Language + ".png";
    if (!ReturnTexture.loadFromFile(ReturnPath))
    {
        cout << "No se pudo cargar el Background." << endl;
        return;
    }

    sf::Texture Scenario1805Texture;
    if (!Scenario1805Texture.loadFromFile("assets/Scenarios/Scenario1805.png"))
    {
        cout << "No se pudo cargar el Scenario1805." << endl;
        return;
    }

    sf::Texture Scenario1864Texture;
    if (!Scenario1864Texture.loadFromFile("assets/Scenarios/Scenario1864.png"))
    {
        cout << "No se pudo cargar el Scenario1864." << endl;
        return;
    }

    sf::Texture Scenario1942Texture;
    if (!Scenario1942Texture.loadFromFile("assets/Scenarios/Scenario1942.png"))
    {
        cout << "No se pudo cargar el Scenario1942." << endl;
        return;
    }

    sf::Texture Scenario1962Texture;
    if (!Scenario1962Texture.loadFromFile("assets/Scenarios/Scenario1962.png"))
    {
        cout << "No se pudo cargar el Scenario1962." << endl;
        return;
    }

    sf::Texture ScenarioSelectionTexture;
    if (!ScenarioSelectionTexture.loadFromFile("assets/ScenarioSelection.png"))
    {
        cout << "No se pudo cargar el ScenarioSelection." << endl;
        return;
    }

    sf::Sprite Background(BackgroundTexture);
    const sf::Vector2u backgroundSize = BackgroundTexture.getSize();
    const sf::Vector2u windowSize = window.getSize();
    Background.setScale({static_cast<float>(windowSize.x) / static_cast<float>(backgroundSize.x),
                         static_cast<float>(windowSize.y) / static_cast<float>(backgroundSize.y)});

    sf::Sprite ReturnButton(ReturnTexture);
    ReturnButton.setScale({0.23f, 0.23f});
    ReturnButton.setPosition({50.f, 50.f});

    sf::Sprite Scenario1805(Scenario1805Texture);
    Scenario1805.setScale({0.3f, 0.3f});
    Scenario1805.setPosition({400.f, 325.f});

    sf::Sprite Scenario1864(Scenario1864Texture);
    Scenario1864.setScale({0.3f, 0.3f});
    Scenario1864.setPosition({1200.f, 325.f});

    sf::Sprite Scenario1942(Scenario1942Texture);
    Scenario1942.setScale({0.3f, 0.3f});
    Scenario1942.setPosition({400.f, 675.f});

    sf::Sprite Scenario1962(Scenario1962Texture);
    Scenario1962.setScale({0.3f, 0.3f});
    Scenario1962.setPosition({1200.f, 675.f});

    sf::Sprite ScenarioSelection(ScenarioSelectionTexture);
    ScenarioSelection.setScale({0.3f, 0.3f});
    ScenarioSelection.setPosition({700.f, 90.f});
    ScenarioSelection.setColor(sf::Color(210, 210, 210));

    while (window.isOpen())
    {
        bool isHoveringScen1864 = false;
        bool isHoveringScen1962 = false;
        bool exitChooseScenario = false;

        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
                return;
            }
            if (const auto *mousePressed = event->getIf<sf::Event::MouseButtonPressed>())
            {
                sf::Vector2f mousePosition = window.mapPixelToCoords(sf::Mouse::getPosition(window));
                bool isHoveringReturnB = ReturnButton.getGlobalBounds().contains(mousePosition);

                if (isHoveringReturnB == true)
                {
                    return;
                }
            }
            if (const auto *mousePressed = event->getIf<sf::Event::MouseButtonPressed>())
            {
                sf::Vector2f mousePosition = window.mapPixelToCoords(sf::Mouse::getPosition(window));
                isHoveringScen1864 = Scenario1864.getGlobalBounds().contains(mousePosition);

                if (isHoveringScen1864 == true)
                {
                    LoadScenario1864(window);
                }
            }
            if (const auto *mousePressed = event->getIf<sf::Event::MouseButtonPressed>())
            {
                sf::Vector2f mousePosition = window.mapPixelToCoords(sf::Mouse::getPosition(window));
                isHoveringScen1962 = Scenario1962.getGlobalBounds().contains(mousePosition);

                if (isHoveringScen1962 == true)
                {
                    return;
                }
            }
        }

        /// For non-working scenarios:
        Scenario1805.setColor(sf::Color(110, 110, 110));
        Scenario1942.setColor(sf::Color(110, 110, 110));

        /// End of non-working scenarios.

        sf::Vector2f mousePosition = window.mapPixelToCoords(sf::Mouse::getPosition(window));
        bool isHoveringReturn = ReturnButton.getGlobalBounds().contains(mousePosition);
        isHoveringScen1864 = Scenario1864.getGlobalBounds().contains(mousePosition);
        isHoveringScen1962 = Scenario1962.getGlobalBounds().contains(mousePosition);

        if (exitChooseScenario)
        {
            return;
        }
        window.clear(sf::Color(30, 30, 45));
        window.setView(window.getDefaultView());
        window.draw(Background);

        window.draw(Scenario1805);
        window.draw(Scenario1942);

        if (isHoveringReturn == true)
        {
            ReturnButton.setColor(sf::Color(190, 190, 190));
            window.draw(ReturnButton);
        }
        else
        {
            ReturnButton.setColor(sf::Color::White);
            window.draw(ReturnButton);
        }

        if (isHoveringScen1864 == true)
        {
            Scenario1864.setColor(sf::Color(190, 190, 190));
            window.draw(Scenario1864);
        }
        else
        {
            Scenario1864.setColor(sf::Color::White);
            window.draw(Scenario1864);
        }

        if (isHoveringScen1962 == true)
        {
            Scenario1962.setColor(sf::Color(190, 190, 190));
            window.draw(Scenario1962);
        }
        else
        {
            Scenario1962.setColor(sf::Color::White);
            window.draw(Scenario1962);
        }
        window.draw(ScenarioSelection);
        window.display();
    }
}

/* int main() {

    double peso, altura, velocidad, angulo;
    double tiempo = 0;
    double gravedad = 9.81;
    double radianes;
    double velocidadY;
    double posicionY;

    cout << "Peso del proyectil (kg): ";
    cin >> peso;

    cout << "Altura del barco (m): ";
    cin >> altura;

    cout << "Velocidad del proyectil (m/s): ";
    cin >> velocidad;

    cout << "Angulo de lanzamiento (grados): ";
    cin >> angulo;

    radianes = angulo * 3.14159265 / 180;

    velocidadY = velocidad * sin(radianes);

    posicionY = altura;

    while (posicionY > 0) {

        tiempo += 0.01;

        posicionY = altura + velocidadY * tiempo
                    - 0.5 * gravedad * tiempo * tiempo;

    }

    cout << "\nEl proyectil cae despues de "
         << tiempo << " segundos." << endl;

    return 0;
}*/
