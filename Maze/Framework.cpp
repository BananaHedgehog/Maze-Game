
// SFML header file for graphics, there are also ones for Audio, Window, System and Network
#include <SFML/Graphics.hpp>
#include <iostream>
#include <memory>
#include <chrono>
#include <thread>
#include "Framework.h"

extern int gScreenWidth;
extern int gScreenHeight;

sf::RenderWindow gWindow;
sf::CircleShape gCircleShape(20, 64);
sf::RectangleShape gRectangleShape;

extern int x;
extern int y;

extern int gTimeDelayMS;

using namespace std::this_thread;
using namespace std::chrono;

EKeyPressed lastKeyPressed{ EKeyPressed::eNone };
sf::Clock gClock;

bool UpdateFramework()
{
    static bool init{ true };

    if (init)
    {
        gWindow = sf::RenderWindow(sf::VideoMode(sf::Vector2u(gScreenWidth, gScreenHeight)), "GPF Circles");
        gCircleShape.setFillColor(sf::Color::Red);
        init = false;
    }

    if (!gWindow.isOpen())
        return false;


    // Handle any pending SFML events
    // These cover keyboard, mouse,joystick etc.
    while (const std::optional event = gWindow.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
            gWindow.close();
    }

    lastKeyPressed = EKeyPressed::eNone;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
        lastKeyPressed = EKeyPressed::eLeft;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
        lastKeyPressed = EKeyPressed::eRight;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up))
        lastKeyPressed = EKeyPressed::eUp;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down))
        lastKeyPressed = EKeyPressed::eDown;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
        lastKeyPressed = EKeyPressed::eSave;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::L))
        lastKeyPressed = EKeyPressed::eLoad;

    // Get the window to display its contents
    gWindow.display();

    sleep_for(milliseconds(gTimeDelayMS));

    // We must clear the winint timeDelayMS;dow each time round the loop
    gWindow.clear();

    // draw our circle shape to the window
   // gWindow.draw(gRedCircleShape);

    return true;
}

void ChangeColour(unsigned char red, unsigned char green,
    unsigned char blue, unsigned char alpha)
{
    gCircleShape.setFillColor({ red,green,blue,alpha });
    gRectangleShape.setFillColor({ red,green,blue,alpha });
}

void DrawCircle(int x, int y, int radius)
{

    gCircleShape.setPosition(sf::Vector2f((float)x, (float)y));
    gCircleShape.setRadius((float)radius);
    // draw our circle shape to the window
    gWindow.draw(gCircleShape);
}

void DrawRectangle(int x, int y, int width, int height)
{
    gRectangleShape.setPosition(sf::Vector2f((float)x, (float)y));
    gRectangleShape.setSize({ (float)width, (float)height });
    // draw our circle shape to the window
    gWindow.draw(gRectangleShape);
}


void GetMousePosition(int& x, int& y)
{
    sf::Vector2i position = sf::Mouse::getPosition(gWindow);

    x = position.x;
    y = position.y;
}

void StartClock()
{
    gClock.restart();
}

float GetElapsedTime()
{
    return gClock.getElapsedTime().asSeconds();
}

bool IsButtonPressed(EButton whichButton)
{
    switch (whichButton)
    {
    case EButton::eLeft:
        return sf::Mouse::isButtonPressed(sf::Mouse::Button::Left);
    case EButton::eRight:
        return sf::Mouse::isButtonPressed(sf::Mouse::Button::Right);
    case EButton::eMiddle:
        return sf::Mouse::isButtonPressed(sf::Mouse::Button::Middle);
    default:
        std::cerr << "unknown button" << std::endl;
        break;
    }

    return false;
}

EKeyPressed GetLastKeyPressed()
{
    return lastKeyPressed;
}