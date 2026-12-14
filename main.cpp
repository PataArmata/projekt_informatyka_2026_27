#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <string>
#include "Game.h"
#include "Menu.h"
#include "GameState.h"

//maszyna stanów kontrolująca aktualny widok okna
enum class ScreenState { 
    Menu, 
    Playing, 
    Scores,
    Summary,
    Exit
};

int main()
{
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Projekt 1. - Arkanoid");
    window.setFramerateLimit(60);

    sf::Font font;
    if (!font.openFromFile("arial.ttf")) {
        std::cerr << "BLAD: Nie udalo sie zaladowac arial.ttf!\n";
    }

    Menu menu(static_cast<float>(window.getSize().x), static_cast<float>(window.getSize().y));
    Game game;
    ScreenState currentState = ScreenState::Menu;
    sf::Clock clock;

    std::vector<int> ostatnieWyniki;

    while (window.isOpen())
    {
        sf::Time dt = clock.restart();

    while (const std::optional event = window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
        {
         window.close();
        }

        if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
        {
        if (currentState == ScreenState::Menu)
            {
                if (keyPressed->scancode == sf::Keyboard::Scancode::Up)
                {
                    menu.przesunG();
                }
                else if (keyPressed->scancode == sf::Keyboard::Scancode::Down)
                {
                    menu.przesunD();
                }
                else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter)
                {
                    if (menu.getSelectedItem() == 0) // nowa gra
                    {
                        game.reset();
                        currentState = ScreenState::Playing;
                    }
                    else if (menu.getSelectedItem() == 1) // wczytaj gre
                    {
                        GameState gs;
                        if (gs.loadFromFile("zapis.txt"))
                        {
                            game.reset();
                            gs.apply(game.getPaletka(), game.getPilka(), game.getBloki());
                            std::cout << "Gra wczytana!\n";
                            currentState = ScreenState::Playing;
                        }
                        else
                        {
                            std::cout << "Blad wczytywania lub brak pliku zapis.txt!\n";
                            }
                        }
                        else if (menu.getSelectedItem() == 2) // ostatnie wyniki
                        {
                            ostatnieWyniki = GameState::loadScores("wyniki.txt");
                            currentState = ScreenState::Scores;
                        }
                        else if (menu.getSelectedItem() == 3) // wyjscie
                        {
                            currentState = ScreenState::Exit;
                            window.close();
                        }
                    }
                }
                else if (currentState == ScreenState::Playing)
                {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::S)
                    {
                        GameState gs;
                        gs.capture(game.getPaletka(), game.getPilka(), game.getBloki());
                        if (gs.saveToFile("zapis.txt"))
                        {
                            std::cout << "Gra zapisana!\n";
                        }
                        else
                        {
                            std::cout << "Blad zapisu gry!\n";
                        }
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                    {
                        currentState = ScreenState::Menu;
                    }
                }
                else if (currentState == ScreenState::Scores)
                {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                    {
                        currentState = ScreenState::Menu;
                    }
                }
                else if (currentState == ScreenState::Summary)
                {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter ||
                        keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                    {
                        currentState = ScreenState::Menu;
                    }
                }
            }
        }

        if (currentState == ScreenState::Playing)
        {
            game.update(dt);
            if (game.isGameOver())
            {
                GameState::saveScore(game.getPunkty(), "wyniki.txt");
                currentState = ScreenState::Summary;
            }
        }

        window.clear(sf::Color(20, 20, 30));

        if (currentState == ScreenState::Menu)
        {
            menu.draw(window);
        }
        else if (currentState == ScreenState::Playing)
        {
            game.render(window);
        }
        else if (currentState == ScreenState::Scores)
        {
            sf::Text tytul(font, "Ostatnie wyniki (ESC - powrot)", 32);
            tytul.setFillColor(sf::Color::Cyan);
            tytul.setPosition({180.f, 80.f});
            window.draw(tytul);

            if (ostatnieWyniki.empty()) {
                sf::Text brak(font, "Brak zapisanych wynikow.", 24);
                brak.setFillColor(sf::Color::White);
                brak.setPosition({250.f, 200.f});
                window.draw(brak);
            } else {
                for (size_t i = 0; i < ostatnieWyniki.size(); i++) {
                    sf::Text linia(font, std::to_string(i + 1) + ".  " + std::to_string(ostatnieWyniki[i]) + " pkt", 26);
                    linia.setFillColor(sf::Color::White);
                    linia.setPosition({310.f, 160.f + i * 45.f});
                    window.draw(linia);
                }
            }
        }
        else if (currentState == ScreenState::Summary)
        {
            sf::Text naglowek(font, game.czyWygrana() ? "WYGRANA!" : "KONIEC GRY", 48);
            naglowek.setFillColor(game.czyWygrana() ? sf::Color::Green : sf::Color::Red);
            naglowek.setPosition({270.f, 140.f});
            window.draw(naglowek);

            sf::Text wynikTekst(font, "Zdobyte punkty: " + std::to_string(game.getPunkty()), 28);
            wynikTekst.setFillColor(sf::Color::White);
            wynikTekst.setPosition({250.f, 240.f});
            window.draw(wynikTekst);

            sf::Text czasTekst(font, "Czas gry: " + std::to_string(game.getCzasSekundy()) + " s", 28);
            czasTekst.setFillColor(sf::Color::Yellow);
            czasTekst.setPosition({250.f, 290.f});
            window.draw(czasTekst);

            sf::Text info(font, "Wcisnij ENTER lub ESC, aby wrocic do menu", 20);
            info.setFillColor(sf::Color(180, 180, 180));
            info.setPosition({200.f, 400.f});
            window.draw(info);
        }

        window.display();
    }

    return 0;
}
