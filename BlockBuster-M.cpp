#include <iostream>
#include <SFML/Graphics.hpp>
#include <fstream>
#include <string>
using namespace std;

int score = 0;
int lives = 3;
sf::Font font;   // loaded once in main

const int WIN_W = 600;
const int WIN_H = 700;
const int HUD_H = 50;

const int ROWS = 8;
const int COLS = 10;
const float BRICKS_Y = 100.f;
const float BRICK_W = 60.f;
const float BRICK_H = 25.f;

const float BALL_SIZE = 12.f;
const int POINTS_HIT = 10;
const int POINTS_BREAK = 50;

float paddleX = 256;
int pressedKey = 0;
const int NONE = 0;
const int LAUNCH = 1;
const int ENTER = 2;
const int ESCAPE = 3;
const int UP = 4;
const int DOWN = 5;

//------------AAAAAAAAAAAA-----
int dx = 0, dy = 0;
bool ballLaunched = false;
int paddleW = 100;
const int PADDLE_Y = 650, PADDLE_SPEED = 8;
const int BALL_START_Y = 638;
int PADDLE_H = 14;


const int MENU = 0, PLAYING = 1, GAME_OVER = 2;
int gameState = MENU;
int menuChoice = 0;
bool playerWon = false;
bool Empty = false;
// ===== Person 2: shared variables used by hitBricks / checkWin / checkBallLost =====
int bricks[ROWS][COLS];
float ballX = 294.f;
float ballY = 638.f;



void clearSave() 
{ ofstream f("savegame.txt"); }


//------------------person 1 code---------------------


//sfml code part 
bool leftHeld() { return sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A); }
bool rightHeld() { return sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D); }

void drawBrick(sf::RenderWindow& window, int row, int col, int hits)
{
	sf::RectangleShape r({ BRICK_W - 2.f, BRICK_H - 2.f });
	r.setPosition({ col * BRICK_W, BRICKS_Y + row * BRICK_H });
	if (hits == 1) r.setFillColor(sf::Color::Green);
	else if (hits == 2) r.setFillColor(sf::Color::Yellow);
	else r.setFillColor(sf::Color::Red);
	window.draw(r);
}

//end of sfml code needed for future

void clearBricks()
{
	for (int i = 0;i < ROWS;i++)
	{
		for (int j = 0;j < COLS;j++)
		{
			bricks[i][j] = 0;
		}
	}
}
bool loadLevel()
{
	int rows, cols;
	ifstream fin("level.txt");

	if (!fin)
	{
		cout << "file not FOUNDDDDDDDDDDD" << endl;
		return false;
	}
	else
	{
		clearBricks();
		int read;
		fin >> rows >> cols;
		if (!fin) return false;

		if ((rows > ROWS) || (rows <= 0) || (cols > COLS) || (cols <= 0))
			return false;

		for (int i = 0;i < rows;i++)
		{
			for (int j = 0;j < cols;j++)
			{
				fin >> read;
				if (!fin)
				{
					return false;
				}
				if ((read > 3) || (read < 0))
					return false;
				bricks[i][j] = read;
			}

		}
	}
	return true;
}

void drawBricks(sf::RenderWindow& window)
{
	for (int i = 0;i < ROWS;i++)
	{
		for (int j = 0;j < COLS;j++)
		{
			if (bricks[i][j] != 0)
			{
				drawBrick(window, i, j, bricks[i][j]);
			}
		}
	}
}

void movePaddle()
{
	if (rightHeld())
		paddleX = paddleX + PADDLE_SPEED;

	if (leftHeld())
		paddleX = paddleX - PADDLE_SPEED;

	//clamping step.
	if (paddleX + paddleW > WIN_W)
		paddleX = WIN_W - paddleW;

	if (paddleX < 0)
		paddleX = 0;
}

void placeBallOnPaddle()
{
	ballX = (paddleX + (paddleW / 2)) - (BALL_SIZE / 2);
	ballY = BALL_START_Y; //paddle's y - its own size also paddly y never changes so theres

	//resetting
	dx = 0;
	dy = 0;
	ballLaunched = false;
}

void launchBall()
{
	//check for space press lives in main.
	dy = -5;
	dx = rand() % 2;
	if (dx == 0)
		dx = -3;
	else
		dx = 3;
	ballLaunched = true;
}

void moveBall()
{
	ballX = ballX + dx; //step 1
	if ((ballX + 12 > WIN_W) || (ballX < 0)) //then we check step 1
	{
		ballX = ballX - dx; //first we reverse, then chng the dx val
		dx = -dx;
	}
	ballY = ballY + dy;
	if (ballY < HUD_H) //window is 0 at the top and 700 at the bottom
	{
		ballY = ballY - dy;
		dy = -dy;
	}
	//if (ballY > WIN_H)
	   //lose a life if it goes beyond bounds , coded elsewhere. 

}

void bounceOnPaddle()
{
	if ((dy > 0) && (ballX <= paddleX + paddleW) && (paddleX <= ballX + BALL_SIZE)
		&& (ballY + BALL_SIZE >= PADDLE_Y) && (ballY <= PADDLE_Y + PADDLE_H))
	{
		ballY = BALL_START_Y;
		dy = -5;
		int part = (ballX + 6 - paddleX) * 4 / paddleW;
		if (part < 0)
			part = 0;
		if (part > 3)
			part = 3;

		if (part == 0)
		{
			dx = -6;
		}
		if (part == 1)
		{
			dx = -3;
		}
		if (part == 2)
		{
			dx = 3;
		}
		if (part == 3)
		{
			dx = 6;
		}

	}
}

// ----- Person 2 (Bricks and scoring) -----

// Checks the 4 corners of the ball's box. Every brick touched loses one hit.
// Returns true if any brick was touched.
bool hitBricks() {
	int cornersX[4] = { (int)ballX, (int)(ballX + BALL_SIZE), (int)ballX, (int)(ballX + BALL_SIZE) };
	int cornersY[4] = { (int)ballY, (int)ballY, (int)(ballY + BALL_SIZE), (int)(ballY + BALL_SIZE) };

	bool touched = false;
	bool hitAlready[ROWS][COLS] = { false };

	for (int i = 0; i < 4; i++) {
		int cx = cornersX[i];
		int cy = cornersY[i];

		if (cy >= (int)BRICKS_Y && cy < (int)BRICKS_Y + ROWS * (int)BRICK_H && cx >= 0 && cx < COLS * (int)BRICK_W) {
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

// All bricks are 0 -> the player wins
void checkWin() {
	if (gameState != PLAYING) return;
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

// Ball fell below the window -> lose a life (0 lives = game over)
void checkBallLost() {
	if (gameState != PLAYING) return;
	if (ballY > WIN_H) {
		lives = lives - 1;
		placeBallOnPaddle();
		if (lives <= 0) {
			playerWon = false;
			gameState = GAME_OVER;
			clearSave();
		}
	}
}

// ----- Person 3's code (unchanged, including his drawHUD) -----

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

bool loadGame()
{
	ifstream file("savegame.txt");
	if (!(file >> score >> lives))
		return false;
	for (int i = 0; i < ROWS; i++)
		for (int j = 0; j < COLS; j++)
			if (!(file >> bricks[i][j]))
				return false;
	paddleX = 256;
	return true;
}

void drawHUD(sf::RenderWindow& window)
{
	// 600 x 50 background strip across the top
	sf::RectangleShape strip({ 600.f, 50.f });
	strip.setFillColor(sf::Color(30, 30, 50));
	window.draw(strip);

	// Score text on the left
	sf::Text scoreText(font, "Score: " + std::to_string(score), 24);
	scoreText.setFillColor(sf::Color::White);
	scoreText.setPosition({ 15.f, 10.f });
	window.draw(scoreText);

	// One red circle per life on the right
	for (int i = 0; i < lives; i++)
	{
		sf::CircleShape life(10.f);
		life.setFillColor(sf::Color::Red);
		life.setPosition({ 480.f + i * 30.f, 15.f });
		window.draw(life);
	}
}

void drawMenu(sf::RenderWindow& window)
{
	// Title
	sf::Text title(font, "BLOCK BUSTER", 48);
	title.setFillColor(sf::Color::Cyan);
	sf::FloatRect tb = title.getLocalBounds();
	title.setPosition({ (WIN_W - tb.size.x) / 2.f, 120.f });   // centered horizontally
	window.draw(title);

	// The three options, in the required order
	std::string options[3] = { "New Game", "Continue", "Exit" };

	for (int i = 0; i < 3; i++)
	{
		sf::Text text(font, options[i], 32);

		if (i == menuChoice)
			text.setFillColor(sf::Color::Yellow);   // selected option
		else
			text.setFillColor(sf::Color::White);

		sf::FloatRect b = text.getLocalBounds();
		text.setPosition({ (WIN_W - b.size.x) / 2.f, 280.f + i * 60.f });
		window.draw(text);

		// Arrow beside the selected option
		if (i == menuChoice)
		{
			sf::Text arrow(font, ">", 32);
			arrow.setFillColor(sf::Color::Yellow);
			arrow.setPosition({ (WIN_W - b.size.x) / 2.f - 40.f, 280.f + i * 60.f });
			window.draw(arrow);
		}
	}
	if (Empty)
	{
		sf::Text msg(font, "No saved game", 24);
		msg.setFillColor(sf::Color::Red);
		sf::FloatRect mb = msg.getLocalBounds();
		msg.setPosition({ (WIN_W - mb.size.x) / 2.f, 480.f });   // below the Exit option
		window.draw(msg);
	}
}

void drawGameOver(sf::RenderWindow& window)
{
	// Message: YOU WIN or GAME OVER
	std::string message = playerWon ? "YOU WIN" : "GAME OVER";

	sf::Text title(font, message, 56);
	title.setFillColor(playerWon ? sf::Color::Green : sf::Color::Red);
	sf::FloatRect tb = title.getLocalBounds();
	title.setPosition({ (WIN_W - tb.size.x) / 2.f, 220.f });
	window.draw(title);

	// Final score
	sf::Text scoreText(font, "Final score: " + std::to_string(score), 32);
	scoreText.setFillColor(sf::Color::White);
	sf::FloatRect sb = scoreText.getLocalBounds();
	scoreText.setPosition({ (WIN_W - sb.size.x) / 2.f, 320.f });
	window.draw(scoreText);

	// Prompt
	sf::Text prompt(font, "Press Enter", 24);
	prompt.setFillColor(sf::Color::Yellow);
	sf::FloatRect pb = prompt.getLocalBounds();
	prompt.setPosition({ (WIN_W - pb.size.x) / 2.f, 400.f });
	window.draw(prompt);
}

void handleInput(sf::RenderWindow& window)
{
	pressedKey = 0;

	while (const std::optional event = window.pollEvent())
	{
		if (event->is<sf::Event::Closed>())
			window.close();
		else if (const auto* key = event->getIf<sf::Event::KeyPressed>())
		{
			if (key->code == sf::Keyboard::Key::Space)
				pressedKey = LAUNCH; // the key the player pressed
			// ... Enter, Escape, Up, Down in the same way
			else if (key->code == sf::Keyboard::Key::Enter)
				pressedKey = ENTER;
			else if (key->code == sf::Keyboard::Key::Escape)
				pressedKey = ESCAPE;
			else if (key->code == sf::Keyboard::Key::Up)
				pressedKey = UP;
			else if (key->code == sf::Keyboard::Key::Down)
				pressedKey = DOWN;
		}
	}

	switch (gameState)
	{
	case MENU:
		if (pressedKey == UP && menuChoice > 0)
			menuChoice = menuChoice - 1;
		else if (pressedKey == DOWN && menuChoice < 2)
			menuChoice = menuChoice + 1;
		else if (pressedKey == ESCAPE)
			gameState = MENU;
		else if (pressedKey == ENTER)
		{
			if (menuChoice == 0)
			{
				score = 0;
				lives = 3;
				paddleX = 256;
				if (loadLevel())
				{
					placeBallOnPaddle();
					gameState = PLAYING;
				}
			}
			else if (menuChoice == 1)
			{
				if (loadGame())
				{
					placeBallOnPaddle();
					gameState = PLAYING;
				}
				else
					Empty = true;
			}
			else if (menuChoice == 2)
				window.close();
		}
		break;

	case PLAYING:
		if (pressedKey == LAUNCH && !ballLaunched)
			launchBall();
		if (pressedKey == ESCAPE)
			saveGame();
		break;

	case GAME_OVER:
		if (pressedKey == ENTER)
			gameState = MENU;
		break;
	}
}



void updateGame()
{
	if (gameState != PLAYING) return;

	movePaddle();
	if (!ballLaunched)
		placeBallOnPaddle();   // ball follows the paddle until launched
	else
	{
		moveBall();
		bounceOnPaddle();
		if (hitBricks())
			dy = -dy;
	}
	checkWin();
	checkBallLost();
}


void drawGame(sf::RenderWindow& window)
{
	window.clear(sf::Color::Black);

	switch (gameState)
	{
	case MENU:
		drawMenu(window);
		break;

	case PLAYING:
	{
		drawBricks(window);
		drawHUD(window);

		// paddle
		sf::RectangleShape p({ (float)paddleW, (float)PADDLE_H });
		p.setPosition({ paddleX, (float)PADDLE_Y });
		window.draw(p);

		// ball
		sf::RectangleShape b({ BALL_SIZE, BALL_SIZE });
		b.setPosition({ ballX, ballY });
		window.draw(b);
		break;
	}

	case GAME_OVER:
		drawGameOver(window);
		break;
	}

	window.display();
}

int main()
{
	sf::RenderWindow window(sf::VideoMode({ 600, 700 }), "Block Buster");
	window.setFramerateLimit(60); // keeps the game speed the same on every laptop
	if (!font.openFromFile("C:/Windows/Fonts/arial.ttf"))
		return -1;   // font failed to load
	while (window.isOpen())
	{
		handleInput(window);
		updateGame();
		drawGame(window);
	}
	return 0;
}

