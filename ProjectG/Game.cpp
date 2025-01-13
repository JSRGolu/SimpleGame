#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <ctime>
#include <string>
#include <iostream>

// Player class
class Player {
private:
    sf::RectangleShape shape;
    float speed;

public:
    Player(float startX, float startY, float width, float height, float speed) : shape(sf::Vector2f(width, height)), speed(speed) {
        shape.setFillColor(sf::Color::Blue);
        shape.setPosition(startX, startY);
    }

    void moveLeft() {
        if (shape.getPosition().x > 0)
            shape.move(-speed, 0);
    }

    void moveRight(float windowWidth) {
        if (shape.getPosition().x + shape.getSize().x < windowWidth)
            shape.move(speed, 0);
    }

    sf::RectangleShape& getShape() { return shape; }
};

// Ball class
class Ball {
private:
    sf::CircleShape shape;
    float speed;

public:
    Ball(float radius, float speed) : shape(radius), speed(speed) {
        shape.setFillColor(sf::Color::Red);
        resetPosition(1000); // Default screen width
    }

    void updatePosition() {
        shape.move(0.0f, speed);
    }

    void resetPosition(float windowWidth) {
        shape.setPosition(static_cast<float>(std::rand() % static_cast<int>(windowWidth)), 0);
    }

    bool isOffScreen(float windowHeight) {
        return shape.getPosition().y > windowHeight;
    }

    sf::CircleShape& getShape() { return shape; }
};

// Game class
class Game {
private:
    sf::RenderWindow window;
    Player player;
    Ball ball;
    sf::Font font;
    sf::Text scoreText;
    int score = 0;
    int total = 0;

public:
    Game()
        : window(sf::VideoMode(1000, 1000), "Catch the Falling Object!"),
        player(450, 950, 100, 20, 15.0f),
        ball(15.0f, 15.0f),
        score(0) {
        window.setFramerateLimit(60);

        // Load font for score display
        if (!font.loadFromFile("arial.ttf")) {
            throw std::runtime_error("Failed to load font");
        }

        // Setup Score Text
        scoreText.setFont(font);
        scoreText.setCharacterSize(24);
        scoreText.setFillColor(sf::Color::White);
        scoreText.setPosition(10, 10);
    }

    void run() {
        while (window.isOpen()) {
            handleEvents();
            update();
            render();
        }
    }

private:
    void handleEvents() {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        // Handle Player Movements
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
            player.moveLeft();
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
            player.moveRight(window.getSize().x);
    }

    void update() {
        ball.updatePosition();

        // Check if the object goes off the screen
        if (ball.isOffScreen(window.getSize().y)) {
            total++;
            ball.resetPosition(window.getSize().x);
        }

        // Check for collision
        if (ball.getShape().getGlobalBounds().intersects(player.getShape().getGlobalBounds())) {
            score++;
            total++;
            ball.resetPosition(window.getSize().x);
        }

        // Update score text
        scoreText.setString("Score: " + std::to_string(score) + "/" + std::to_string(total));
    }

    void render() {
        window.clear();
        window.draw(player.getShape());
        window.draw(ball.getShape());
        window.draw(scoreText);
        window.display();
    }
};

int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    try {
        Game game;
        game.run();
    }
    catch (const std::exception& e) {
        // Handle errors (e.g., failed to load font)
        std::cerr << e.what() << std::endl;
        return -1;
    }

    return 0;
}