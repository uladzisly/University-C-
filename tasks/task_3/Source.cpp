#include <SFML/Graphics.hpp>

int main() {
    const int  GRID_SIZE = 10; 
    const float CELL_SIZE = 50.f;
    const unsigned int WINDOW_SIZE = static_cast<unsigned int>(GRID_SIZE * CELL_SIZE);

    sf::RenderWindow window(sf::VideoMode(WINDOW_SIZE, WINDOW_SIZE), "LAB_3");
    window.setFramerateLimit(60);

    sf::RectangleShape cell(sf::Vector2f(CELL_SIZE, CELL_SIZE));
    cell.setOutlineColor(sf::Color::Black);
    cell.setOutlineThickness(-1.f);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        window.clear(sf::Color::White);

        for (int i = 0; i < GRID_SIZE; i++) { 
            for (int j = 0; j < GRID_SIZE; j++) {
                cell.setPosition(j * CELL_SIZE, i * CELL_SIZE);

                if (i >= GRID_SIZE / 2 - 1 && i <= GRID_SIZE / 2 &&
                    j >= GRID_SIZE / 2 - 1 && j <= GRID_SIZE / 2)
                    cell.setFillColor(sf::Color::Green);
                else
                    cell.setFillColor(sf::Color::White);

                window.draw(cell);
            }
        }

        window.display();
    }

    return 0;
}
