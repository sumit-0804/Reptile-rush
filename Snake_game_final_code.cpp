#include <SFML/Graphics.hpp>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <sstream>

struct ScorePopup {
    sf::Text text;
    sf::Vector2f position;
    float lifetime;
};

enum Direction { Up, Down, Left, Right };

// Everything that belongs to one snake. Adding a snake means adding one of these.
struct Snake {
    std::vector<sf::RectangleShape> body;
    Direction dir;
    int score;
    sf::Keyboard::Key up, down, left, right;
    sf::Color colour;
    int rowOffset;
};

// The one description of what a new snake looks like.
static void spawn(Snake& s, int gridSize, int blockSize) {
    s.body.clear();
    for (int i = 0; i < 3; i++) {
        sf::RectangleShape seg(sf::Vector2f(blockSize, blockSize));
        seg.setFillColor(s.colour);
        seg.setPosition(blockSize * (gridSize / 2 - i), blockSize * (gridSize / 2 + s.rowOffset));
        s.body.push_back(seg);
    }
    s.dir = Right;
    s.score = 0;
}

int main() {
    srand((unsigned int)time(0));

    const int blockSize = 20;
    const int gridSize = 30; // 600x600 grid
    int foodsEaten = 0;
    float speed = 0.15f; // faster initial speed
    bool isPaused = false;
    bool isGameOver = false;
    int loser = -1;

    // ---------- Window ----------
    sf::RenderWindow window(sf::VideoMode(800, 800), "Snake Game");
    sf::Clock clock;
    float moveTimer = 0;

    sf::View view(sf::FloatRect(0, 0, 600, 600));
    window.setView(view);

    // ---------- Snakes ----------
    // How many snakes there are is written here, and nowhere else in this file.
    std::vector<Snake> players;
    players.push_back({ {}, Right, 0,
                        sf::Keyboard::Up, sf::Keyboard::Down, sf::Keyboard::Left, sf::Keyboard::Right,
                        sf::Color(0, 180, 0), 0 });
    players.push_back({ {}, Right, 0,
                        sf::Keyboard::W, sf::Keyboard::S, sf::Keyboard::A, sf::Keyboard::D,
                        sf::Color(180, 0, 0), 5 });
    for (size_t p = 0; p < players.size(); p++) spawn(players[p], gridSize, blockSize);

    // ---------- Food ----------
    sf::CircleShape food(blockSize / 2.f);
    food.setFillColor(sf::Color::Red);
    food.setPosition((rand() % gridSize) * blockSize, (rand() % gridSize) * blockSize);

    // ---------- Bonus Food ----------
    sf::CircleShape bonusFood(blockSize / 2.f);
    bonusFood.setPointCount(6); // hexagon
    bonusFood.setFillColor(sf::Color::Magenta);
    bool bonusActive = false;
    sf::Clock bonusClock;

    // ---------- Obstacles ----------
    std::vector<sf::RectangleShape> obstacles;
    for (int i = 0; i < 10; i++) {
        sf::RectangleShape obs(sf::Vector2f(blockSize, blockSize));
        obs.setFillColor(sf::Color(139, 69, 19));
        obs.setPosition((rand() % gridSize) * blockSize, (rand() % gridSize) * blockSize);
        obstacles.push_back(obs);
    }

    // ---------- Font & Score ----------
    sf::Font font;
    if (!font.loadFromFile("arial.ttf")) return -1;
    sf::Text scoreText("", font, 24);
    scoreText.setFillColor(sf::Color::White);

    std::vector<ScorePopup> popups;

    // ---------- Buttons ----------
    sf::RectangleShape pauseButton(sf::Vector2f(80, 30)), playButton(sf::Vector2f(80,30)), restartButton(sf::Vector2f(80,30));
    pauseButton.setFillColor(sf::Color::Yellow);
    playButton.setFillColor(sf::Color::Blue);
    restartButton.setFillColor(sf::Color::Green);

    sf::Text pauseText("Pause", font, 16), playText("Play", font, 16), restartText("Restart", font, 16);
    pauseText.setFillColor(sf::Color::Black);
    playText.setFillColor(sf::Color::White);
    restartText.setFillColor(sf::Color::Black);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::Resized) {
                sf::FloatRect visibleArea(0, 0, 600, 600);
                view = sf::View(visibleArea);
                window.setView(view);
            }

            if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
                sf::Vector2f mPos = window.mapPixelToCoords(sf::Vector2i(event.mouseButton.x, event.mouseButton.y));
                if (pauseButton.getGlobalBounds().contains(mPos)) isPaused = true;
                if (playButton.getGlobalBounds().contains(mPos)) isPaused = false;
                if (restartButton.getGlobalBounds().contains(mPos)) {
                    // Reset everything
                    for (size_t p = 0; p < players.size(); p++) spawn(players[p], gridSize, blockSize);
                    food.setPosition((rand() % gridSize) * blockSize, (rand() % gridSize) * blockSize);
                    bonusActive = false;
                    obstacles.clear();
                    for (int i = 0; i < 10; i++) {
                        sf::RectangleShape obs(sf::Vector2f(blockSize, blockSize));
                        obs.setFillColor(sf::Color(139, 69, 19));
                        obs.setPosition((rand() % gridSize) * blockSize, (rand() % gridSize) * blockSize);
                        obstacles.push_back(obs);
                    }
                    foodsEaten = 0;
                    speed = 0.15f; // reset initial speed
                    isPaused = false;
                    isGameOver = false;
                    loser = -1;
                    popups.clear();
                }
            }
        }

        // Update button positions
        pauseButton.setPosition(600 - 270, 10);
        playButton.setPosition(600 - 180, 10);
        restartButton.setPosition(600 - 90, 10);
        pauseText.setPosition(pauseButton.getPosition().x + 10, 15);
        playText.setPosition(playButton.getPosition().x + 15, 15);
        restartText.setPosition(restartButton.getPosition().x + 5, 15);

        // Direction input
        if (!isPaused && !isGameOver) {
            for (size_t p = 0; p < players.size(); p++) {
                Snake& s = players[p];
                if (sf::Keyboard::isKeyPressed(s.up) && s.dir != Down) s.dir = Up;
                if (sf::Keyboard::isKeyPressed(s.down) && s.dir != Up) s.dir = Down;
                if (sf::Keyboard::isKeyPressed(s.left) && s.dir != Right) s.dir = Left;
                if (sf::Keyboard::isKeyPressed(s.right) && s.dir != Left) s.dir = Right;
            }
        }

        // Movement timer
        moveTimer += clock.restart().asSeconds();
        if (!isPaused && !isGameOver && moveTimer >= speed) {
            moveTimer = 0;

            for (size_t p = 0; p < players.size(); p++) {
                Snake& s = players[p];

                for (int i = s.body.size()-1; i > 0; i--)
                    s.body[i].setPosition(s.body[i-1].getPosition());

                sf::Vector2f headPos = s.body[0].getPosition();
                switch(s.dir) {
                    case Up: headPos.y -= blockSize; break;
                    case Down: headPos.y += blockSize; break;
                    case Left: headPos.x -= blockSize; break;
                    case Right: headPos.x += blockSize; break;
                }
                s.body[0].setPosition(headPos);

                // Collision with food
                if (s.body[0].getGlobalBounds().intersects(food.getGlobalBounds())) {
                    sf::RectangleShape newSeg(sf::Vector2f(blockSize, blockSize));
                    newSeg.setFillColor(s.colour);
                    newSeg.setPosition(s.body[s.body.size()-1].getPosition());
                    s.body.push_back(newSeg);
                    s.score += 10;
                    foodsEaten++;

                    // Score popup
                    ScorePopup popup;
                    popup.text.setFont(font);
                    popup.text.setCharacterSize(18);
                    popup.text.setFillColor(sf::Color::Yellow);
                    popup.text.setString("+10");
                    popup.position = headPos;
                    popup.lifetime = 1.0f;
                    popups.push_back(popup);

                    // Bonus food every 5 foods eaten
                    if (foodsEaten % 5 == 0) {
                        bonusActive = true;
                        bonusClock.restart(); // start 5-second timer
                        bonusFood.setPointCount(6); // hexagon
                        bonusFood.setRadius(blockSize / 2.f);
                        bonusFood.setFillColor(sf::Color::Magenta);
                        bonusFood.setPosition((rand() % gridSize) * blockSize, (rand() % gridSize) * blockSize);
                    }

                    // Spawn new regular food
                    food.setPosition((rand() % gridSize) * blockSize, (rand() % gridSize) * blockSize);

                    // Gradually increase speed
                    if (speed > 0.05f) speed -= 0.005f;
                }

                // Collision with bonus food
                if (bonusActive && s.body[0].getGlobalBounds().intersects(bonusFood.getGlobalBounds())) {
                    s.score += 50;
                    bonusActive = false;

                    ScorePopup popup;
                    popup.text.setFont(font);
                    popup.text.setCharacterSize(18);
                    popup.text.setFillColor(sf::Color::Cyan);
                    popup.text.setString("+50 Bonus Point");
                    popup.position = headPos;
                    popup.lifetime = 1.0f;
                    popups.push_back(popup);
                }

                // Collision with tail
                for (size_t i = 1; i < s.body.size(); i++)
                    if (s.body[0].getPosition() == s.body[i].getPosition())
                        { isGameOver = true; loser = (int)p; }

                // Collision with another snake
                for (size_t q = 0; q < players.size(); q++)
                    if (q != p)
                        for (size_t i = 0; i < players[q].body.size(); i++)
                            if (s.body[0].getPosition() == players[q].body[i].getPosition())
                                { isGameOver = true; loser = (int)p; }

                // Collision with walls
                if (headPos.x < 0 || headPos.x >= gridSize*blockSize || headPos.y < 0 || headPos.y >= gridSize*blockSize)
                    { isGameOver = true; loser = (int)p; }

                // Collision with obstacles
                for (size_t i = 0; i < obstacles.size(); i++)
                    if (s.body[0].getGlobalBounds().intersects(obstacles[i].getGlobalBounds()))
                        { isGameOver = true; loser = (int)p; }
            }

            // Bonus disappear after 5 seconds
            if (bonusActive && bonusClock.getElapsedTime().asSeconds() >= 5.0f) {
                bonusActive = false;
            }
        }

        // ---------- Draw ----------
        window.clear(sf::Color(50,50,50));

        // Grid
        for (int i = 0; i <= gridSize*blockSize; i += blockSize) {
            sf::Vertex line1[] = { sf::Vertex(sf::Vector2f((float)i,0), sf::Color(80,80,80)),
                                   sf::Vertex(sf::Vector2f((float)i,(float)gridSize*blockSize), sf::Color(80,80,80)) };
            window.draw(line1,2,sf::Lines);
            sf::Vertex line2[] = { sf::Vertex(sf::Vector2f(0,(float)i), sf::Color(80,80,80)),
                                   sf::Vertex(sf::Vector2f((float)gridSize*blockSize,(float)i), sf::Color(80,80,80)) };
            window.draw(line2,2,sf::Lines);
        }

        // Obstacles
        for (size_t i =0;i<obstacles.size();i++) window.draw(obstacles[i]);

        // Snake with gradient
        for (size_t p = 0; p < players.size(); p++) {
            Snake& s = players[p];
            for (size_t i=0;i<s.body.size();i++){
                int shade = 180 - (int)i*30;
                if (shade<50) shade = 50;
                s.body[i].setFillColor(sf::Color(s.colour.r * shade / 180, s.colour.g * shade / 180, s.colour.b * shade / 180));
                window.draw(s.body[i]);
            }
        }

        // Snake eyes
        for (size_t p = 0; p < players.size(); p++) {
            sf::Vector2f headPos = players[p].body[0].getPosition();
            sf::CircleShape eye1(3), eye2(3), pupil1(1), pupil2(1);
            eye1.setFillColor(sf::Color::White); eye2.setFillColor(sf::Color::White);
            pupil1.setFillColor(sf::Color::Black); pupil2.setFillColor(sf::Color::Black);
            eye1.setPosition(headPos.x+4, headPos.y+4); eye2.setPosition(headPos.x+blockSize-8, headPos.y+4);
            pupil1.setPosition(eye1.getPosition().x+1, eye1.getPosition().y+1); pupil2.setPosition(eye2.getPosition().x+1, eye2.getPosition().y+1);
            window.draw(eye1); window.draw(eye2); window.draw(pupil1); window.draw(pupil2);
        }

        // Food
        window.draw(food);
        if (bonusActive) window.draw(bonusFood);

        // Buttons
        window.draw(pauseButton); window.draw(pauseText);
        window.draw(playButton); window.draw(playText);
        window.draw(restartButton); window.draw(restartText);

        // Score
        std::stringstream ss;
        for (size_t p = 0; p < players.size(); p++)
            ss << (p ? "   " : "") << "P" << (p+1) << ": " << players[p].score;
        scoreText.setString(ss.str());
        window.draw(scoreText);

        // Score popups
        for (size_t i=0;i<popups.size();i++){
            popups[i].text.setPosition(popups[i].position);
            window.draw(popups[i].text);
            popups[i].position.y -= 0.5f;
            popups[i].lifetime -= 0.02f;
        }
        // Remove expired popups
        for (size_t i=0;i<popups.size();){
            if (popups[i].lifetime <=0) popups.erase(popups.begin()+i);
            else i++;
        }

        // Game Over
        if (isGameOver) {
            sf::Text goText("", font, 40);
            goText.setFillColor(sf::Color::Red);
            std::stringstream ss2;
            ss2 << "Game Over!";
            if (loser >= 0) ss2 << "\nPlayer " << (loser+1) << " lost";
            for (size_t p = 0; p < players.size(); p++)
                ss2 << "\nP" << (p+1) << ": " << players[p].score;
            goText.setString(ss2.str());
            goText.setPosition(600/4, 600/2 - 50);
            window.draw(goText);
        }

        window.display();
    }

    return 0;
}
