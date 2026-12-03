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