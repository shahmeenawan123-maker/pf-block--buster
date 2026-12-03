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