#include <SFML/Graphics.hpp>
#include <string>
using namespace std;

const int ROWS = 8, COLS = 10;
const float BRICK_W = 60.f, BRICK_H = 25.f, BRICKS_Y = 100.f;
const int BALL_SIZE = 12;
const int POINTS_HIT = 10, POINTS_BREAK = 50;

int bricks[ROWS][COLS];
int ballX = 300, ballY = 400;
int score = 0;

void spawnPowerUp(int row, int col) {}   // Person 3 ka, abhi khali


    bool hitBricks() {
        int cornersX[4] = { ballX, ballX + BALL_SIZE, ballX,               ballX + BALL_SIZE };
        int cornersY[4] = { ballY, ballY,               ballY + BALL_SIZE, ballY + BALL_SIZE };

        bool touched = false;
        bool hitAlready[ROWS][COLS] = { false };

        for (int i = 0; i < 4; i++) {
            int cx = cornersX[i];
            int cy = cornersY[i];

            if (cy >= BRICKS_Y && cy < BRICKS_Y + ROWS * BRICK_H && cx >= 0 && cx < COLS * BRICK_W) {
                int row = (cy - (int)BRICKS_Y) / (int)BRICK_H;
                int col = cx / (int)BRICK_W;

                if (bricks[row][col] > 0 && !hitAlready[row][col]) {
                    bricks[row][col] = bricks[row][col] - 1;
                    hitAlready[row][col] = true;

                    if (bricks[row][col] == 0) {
                        score = score + POINTS_BREAK;
                    }
                    else {
                        score = score + POINTS_HIT;
                    }

                    touched = true;
                }
            }
        }

        return touched;
    }
    

int main() {
    sf::RenderWindow window(sf::VideoMode({ 600, 700 }), "Test hitBricks");
    window.setFramerateLimit(60);

    // test ke liye bricks (sirf is test mein, GitHub par mat daalna)
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            bricks[r][c] = (r % 3) + 1;

    sf::Color colors[4] = { sf::Color(25, 25, 45), sf::Color::Green,
                            sf::Color::Yellow, sf::Color::Red };
    sf::RectangleShape brick({ BRICK_W - 2, BRICK_H - 2 });
    sf::CircleShape ball(6.f);

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();
            else if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Space)
                    hitBricks();          // Space dabane par ek baar test
            }
        }

        // ball ko haath se hilao (arrow keys)
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))  ballX -= 3;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) ballX += 3;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up))    ballY -= 3;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down))  ballY += 3;

        window.setTitle("Score: " + to_string(score));

        window.clear(sf::Color(25, 25, 45));
        for (int r = 0; r < ROWS; r++)
            for (int c = 0; c < COLS; c++)
                if (bricks[r][c] > 0) {
                    brick.setFillColor(colors[bricks[r][c]]);
                    brick.setPosition({ c * BRICK_W + 1, BRICKS_Y + r * BRICK_H + 1 });
                    window.draw(brick);
                }
        ball.setPosition({ (float)ballX, (float)ballY });
        window.draw(ball);
        window.display();
    }
}