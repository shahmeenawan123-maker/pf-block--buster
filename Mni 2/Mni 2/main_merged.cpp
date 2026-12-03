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