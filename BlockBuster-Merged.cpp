//#include <SFML/Graphics.hpp>   // window, shapes, text, keyboard (SFML)
//#include <fstream>             // ifstream / ofstream: reading level.txt, saving
//#include <iostream>            
//#include <cstdlib>             // rand, srand: random launch direction
//#include <ctime>               // time: seeds srand(time(0))
//#include <string>              
//#include <string>
//using namespace std;
//
//// ====================DECLARING VARIABLES=====================================//
//
//// ---------- Constants ----------
//const int ROWS = 8, COLS = 10;
//const float BRICK_W = 60.f, BRICK_H = 25.f, BRICKS_Y = 100.f;
//const int WIN_W = 600, WIN_H = 700, HUD_H = 50;
//const int PADDLE_Y = 650, PADDLE_H = 14, PADDLE_SPEED = 8;
//const int BALL_SIZE = 12, BALL_START_Y = 638;
//const int POINTS_HIT = 10, POINTS_BREAK = 50;
//
//// ---------- Game variables ----------
//int bricks[ROWS][COLS];
//int paddleX = 250, paddleW = 100;
//int ballX = 300, ballY = 400;
//int dx = 0, dy = 0;
//bool ballLaunched = false;
//int score = 0;
//int LIVES = 3;
//
//
//// ================= SFML HELPERS (drawing, text, keys) =================
//
//sf::Font font;
//
//// One colour per number that can be in bricks[][] (from the PDF)
//const sf::Color BG_COLOR(25, 25, 45);
//const sf::Color brickColors[4] = {
//    sf::Color(25, 25, 45),   // 0: no brick (same as the background)
//    sf::Color::Green,        // 1: one hit left
//    sf::Color::Yellow,       // 2: two hits left
//    sf::Color::Red           // 3: three hits left
//};
//
//// Loads a font from Windows so you don't need to ship a font file.
//// Call once in main. Returns false if the font could not be loaded.
//bool loadFont()
//{
//    return font.openFromFile("C:/Windows/Fonts/arial.ttf");
//}
//
//// ---------- Drawing ----------
//
//// Draws ONE brick. You decide which bricks to draw (your loops, skipping 0s).
//void drawBrick(sf::RenderWindow& window, int r, int c, int hitsLeft)
//{
//    sf::RectangleShape brick({ BRICK_W - 2, BRICK_H - 2 });   // smaller, so a gap shows
//    brick.setFillColor(brickColors[hitsLeft]);
//    brick.setPosition({ c * BRICK_W + 1, BRICKS_Y + r * BRICK_H + 1 });
//    window.draw(brick);
//}
//
//void drawPaddle(sf::RenderWindow& window, int x, int width)
//{
//    sf::RectangleShape paddle({ (float)width, (float)PADDLE_H });
//    paddle.setFillColor(sf::Color::Cyan);
//    paddle.setPosition({ (float)x, (float)PADDLE_Y });
//    window.draw(paddle);
//}
//
//// x, y is the top-left corner of the ball's 12 x 12 box
//void drawBall(sf::RenderWindow& window, int x, int y)
//{
//    sf::CircleShape ball(BALL_SIZE / 2.f);                  // radius 6
//    ball.setFillColor(sf::Color::White);
//    ball.setPosition({ (float)x, (float)y });
//    window.draw(ball);
//}
//
//// ---------- Text ----------
//
//void drawText(sf::RenderWindow& window, const std::string& message,
//    float x, float y, unsigned int size)
//{
//    sf::Text text(font, message, size);
//    text.setFillColor(sf::Color::White);
//    text.setPosition({ x, y });
//    window.draw(text);
//}
//
//// Same, but centred left-to-right (useful for the error message, menu, end screens)
//void drawTextCentered(sf::RenderWindow& window, const std::string& message,
//    float y, unsigned int size)
//{
//    sf::Text text(font, message, size);
//    text.setFillColor(sf::Color::White);
//    float width = text.getLocalBounds().size.x;
//    text.setPosition({ (WIN_W - width) / 2.f, y });
//    window.draw(text);
//}
//
//// ---------- Keys ----------
//
//// Held-down keys: true on every frame the key is held
//bool leftHeld()
//{
//    return sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) ||
//        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A);
//}
//
//bool rightHeld()
//{
//    return sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) ||
//        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D);
//}
//
//// One-press keys: saved in pressedKey for ONE frame, then reset to KEY_NONE
//const int KEY_NONE = 0, KEY_SPACE = 1, KEY_ENTER = 2,
//KEY_ESCAPE = 3, KEY_UP = 4, KEY_DOWN = 5;
//int pressedKey = KEY_NONE;
//
//// Call once per frame at the start of your input step.
//// Also handles the window's X button.
//void readEvents(sf::RenderWindow& window)
//{
//    pressedKey = KEY_NONE;
//    while (const std::optional event = window.pollEvent())
//    {
//        if (event->is<sf::Event::Closed>())
//            window.close();
//        else if (const auto* key = event->getIf<sf::Event::KeyPressed>())
//        {
//            if (key->code == sf::Keyboard::Key::Space)       pressedKey = KEY_SPACE;
//            else if (key->code == sf::Keyboard::Key::Enter)  pressedKey = KEY_ENTER;
//            else if (key->code == sf::Keyboard::Key::Escape) pressedKey = KEY_ESCAPE;
//            else if (key->code == sf::Keyboard::Key::Up)     pressedKey = KEY_UP;
//            else if (key->code == sf::Keyboard::Key::Down)   pressedKey = KEY_DOWN;
//        }
//    }
//}
//
////================================  END OF SFML===============================
//
////================================CODING PART FINALLY================================
//
//
//void clearBricks()
//{
//    for (int i = 0;i < ROWS;i++)
//    {
//        for (int j = 0;j < COLS;j++)
//        {
//            bricks[i][j] = 0;
//        }
//    }
//}
//bool loadLevel()
//{
//    int rows,cols;
//    ifstream fin("level.txt");
//
//    if (!fin)
//    {
//        return false; 
//    }
//    else
//    {
//        clearBricks();
//        int read;
//        fin >> rows>> cols;
//        if (!fin) return false;
//
//        if ((rows > ROWS) || (rows <= 0) || (cols > COLS) || (cols <= 0))
//            return false;
//
//        for (int i = 0;i < rows;i++)
//        {
//            for (int j = 0;j < cols;j++)
//            {
//                fin >> read;
//                if (!fin)
//                {
//                    return false;
//                }
//                if ((read > 3) || (read < 0))
//                    return false;
//                bricks[i][j] = read;
//            }
//          
//        }
//    }
//    return true;
//}
//
//void drawBricks(sf::RenderWindow& window)
//{
//    for (int i = 0;i < ROWS;i++)
//    {
//        for (int j = 0;j < COLS;j++)
//        {
//            if (bricks[i][j] != 0)
//            {
//                drawBrick(window, i, j, bricks[i][j]);
//            }
//        }
//    }
//}
//
//void movePaddle()
//{
//    if (rightHeld())
//        paddleX = paddleX + PADDLE_SPEED;
//
//    if (leftHeld())
//        paddleX=paddleX - PADDLE_SPEED;
//
//    //clamping step.
//    if (paddleX+paddleW>WIN_W)
//        paddleX = WIN_W-paddleW;
//
//    if (paddleX<0)
//        paddleX = 0;
//}
//
//void placeBallOnPaddle()
//{
//    ballX = (paddleX+(paddleW/2))-(BALL_SIZE/2);
//    ballY = BALL_START_Y; //paddle's y - its own size also paddly y never changes so theres
//    
//    //resetting
//    dx = 0;
//    dy = 0;
//    ballLaunched = false;
//}
//
//void launchBall()
//{
//    //check for space press lives in main.
//    dy = -5;
//    dx = rand() % 2;
//    if (dx == 0)
//        dx = -3;
//    else
//        dx = 3;
//    ballLaunched = true;
//}
//
//void moveBall()
//{
//    ballX = ballX + dx; //step 1
//    if ((ballX+12 > WIN_W) || (ballX < 0)) //then we check step 1
//    {
//        ballX = ballX - dx; //first we reverse, then chng the dx val
//        dx = -dx; 
//    }
//    ballY = ballY + dy;
//    if (ballY < HUD_H) //window is 0 at the top and 700 at the bottom
//    {
//        ballY = ballY - dy;
//        dy = -dy;
//    }
//    //if (ballY > WIN_H)
//       //lose a life if it goes beyond bounds , coded elsewhere. 
//        
//}
//
//void bounceOnPaddle()
//{
//    if ((dy > 0) && (ballX<=paddleX+paddleW)&&(paddleX<=ballX+BALL_SIZE)
//        &&(ballY+BALL_SIZE>=PADDLE_Y)&&(ballY<=PADDLE_Y+PADDLE_H))
//    {
//        ballY = BALL_START_Y;
//        dy = -5;
//        int part = (ballX + 6 - paddleX) * 4 / paddleW;
//        if (part < 0)
//            part = 0;
//        if (part > 3)
//            part = 3;
//
//        if (part == 0)
//        {
//            dx = -6;
//        }
//        if (part == 1)
//        {
//            dx = -3;
//        }
//        if (part == 2)
//        {
//            dx = 3;
//        }
//        if (part == 3)
//        {
//            dx = 6;
//        }
//
//    }
//}