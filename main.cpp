#include "ComplexPlane.h"
#include <SFML/System/Vector2.hpp>




using namespace sf;

using namespace std;




int main()

{

 int pixelWidth = VideoMode::getDesktopMode().width / 2;

 int pixelHeight = VideoMode::getDesktopMode().height / 2;

 VideoMode vm(pixelWidth, pixelHeight);

 RenderWindow window(vm, "MATH", Style::Default);

 ComplexPlane math(pixelWidth, pixelHeight);

 Font cFont;
 cFont.loadFromFile("lobster.otf");
 Text myText;
 myText.setFont(cFont);
 myText.setCharacterSize(40);
 myText.setPosition(0, 0);
 myText.setFillColor(Color::Red);


 while (window.isOpen())

 {

 ///Input

 	Event event;
	while (window.pollEvent(event))
	{
		if (event.type == Event::Closed) window.close();
		if (event.type == Event::MouseButtonPressed)
		{
			if (event.mouseButton.button == sf::Mouse::Left)
			{
				math.zoomIn();
				Vector2i clickPos;
				clickPos.x = event.mouseButton.x;
				clickPos.y = event.mouseButton.y;
				math.setCenter(clickPos);
			}
			if (event.mouseButton.button == sf::Mouse::Right)
			{
				math.zoomOut();
				Vector2i clickPos;
				clickPos.x = event.mouseButton.x;
				clickPos.y = event.mouseButton.y;
				math.setCenter(clickPos);
			}
		}

			if (event.type == Event::MouseMoved){
				Vector2i mousePos;
				mousePos.x = event.mouseMove.x;
				mousePos.y = event.mouseMove.y;
				math.setMouseLocation(mousePos);

			}
	}
	
	if (Keyboard::isKeyPressed(Keyboard::Escape))
	{
		window.close();
	}




			




 ///Update
	math.updateRender();
	math.loadText(myText);



 ///Draw

 window.clear();

 window.draw(math);
 window.draw(myText);

 window.display();

 }




}