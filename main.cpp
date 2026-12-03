#include <SFML/Graphics.hpp>
#include <string>
using namespace std;

const int ROWS = 8, COLS = 10;
const float BRICK_W = 60.f, BRICK_H = 25.f, BRICKS_Y = 100.f;
const int BALL_SIZE = 12;
const int POINTS_HIT = 10, POINTS_BREAK = 50;
const int MENU = 0, PLAYING = 1, GAME_OVER = 2;
int gameState = PLAYING;
bool playerWon = false;
void clearSave() {}
int bricks[ROWS][COLS];
int ballX = 300, ballY = 400;
int score = 0;
const int START_LIVES = 3;
int lives = START_LIVES;
void placeBallOnPaddle() {}   // Person 1 ka, abhi khali
void spawnPowerUp(int row, int col) {}   // Person 3 ka, abhi khali

/////// added cleargame(); function and updated savegame(); function
void clearSave() { ofstream f("savegame.txt"); }
void saveGame()
{
    ofstream file("savegame.txt");
    file << score << " " << lives << "\n";
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
            file << bricks[i][j] << " ";
        file << "\n";
    }
    gameState = MENU;
}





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
void checkWin() {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            if (bricks[r][c] > 0) {
                return;
            }
        }
    }

    playerWon = true;
    gameState = GAME_OVER;
    clearSave();
}
void checkBallLost() {
    if (ballY > 700) {
        lives = lives - 1;
        placeBallOnPaddle();

        if (lives == 0) {
            playerWon = false;
            gameState = GAME_OVER;
            clearSave();
        }
    }
}





int main() {
    sf::RenderWindow window(sf::VideoMode({ 600, 700 }), "Test checkBallLost");
    window.setFramerateLimit(60);

    // TEST: saari bricks bhari hui (taake checkWin beech mein na chale)
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            bricks[r][c] = (r % 3) + 1;

    // TEST: ball neeche gir chuki hai
    ballX = 300;
    ballY = 705;

    sf::Color colors[4] = { sf::Color(25, 25, 45), sf::Color::Green,
                            sf::Color::Yellow, sf::Color::Red };
    sf::RectangleShape brick({ BRICK_W - 2, BRICK_H - 2 });
    sf::CircleShape ball(6.f);

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();
            else if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Space) {
                    hitBricks();
                    checkWin();
                    checkBallLost();
                }
            }
        }

        // ball ko haath se hilao (arrow keys)
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))  ballX -= 3;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) ballX += 3;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up))    ballY -= 3;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down))  ballY += 3;

        window.setTitle("Lives: " + to_string(lives) + "  State: " + to_string(gameState));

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


