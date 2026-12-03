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