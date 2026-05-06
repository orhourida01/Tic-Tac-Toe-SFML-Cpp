// jeu.h
#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <stdexcept>

enum class etatJeu { MENU, JOUER, APROPOS, DEF , WIN };
enum class loseCause {NONE, COLLISION, TIMEOUT};
struct MenuButton {
    sf::RectangleShape shape;
    sf::Text text;
    bool isHovered = false;
};

class jeu {
private:
    sf::RenderWindow* window;
    sf::VideoMode vidmod;
    sf::Event ev;
    etatJeu etat;

    sf::Font tfont;
    sf::Font bfont;
    sf::Texture menuBackgroundTex;
    sf::Sprite menuBackground;
    sf::Text title;
    

    std::vector<MenuButton> menuButtons;


    // constants
    const sf::Color normalColor = sf::Color(70, 70, 70);
    const sf::Color hoverColor = sf::Color(100, 100, 100);
    const sf::Color textColor = sf::Color::White;

    // map things
    sf::Texture mapTex;
    sf::Sprite map;
    sf::Texture playertex;
    sf::Sprite player;
    float playerSpeed = 1.f;  // pixels per second
    sf::View view;
    sf::View hudView;
    sf::Clock clock;
    sf::RectangleShape r1;
    sf::RectangleShape r2;
    sf::RectangleShape r3;
    sf::RectangleShape r4;
    sf::Texture obsTex[4];
    std::vector<sf::Sprite> obstacles;
    bool isJumping = false;
    sf::Clock jumpClock;
    float jumpDuration = 0.4f;
    int timerValue;
    sf::Clock timerClock;
    sf::Texture TimerTex;
    sf::Sprite TimerHl;
    sf::Text timerText;

    loseCause cause = loseCause::NONE;
    sf::Texture loseTex;
    sf::Sprite lose;
    sf::Texture winTex;
    sf::Sprite win;
private:
    void init();
    void initMenu();
    MenuButton createButton(const std::string& text, const sf::Vector2f& position, const sf::Vector2f& size);

    void updateMenu();
    void renderMenu();

    void initGame();
    sf::Sprite createobst(sf::Texture& obstx, sf::Vector2f pos, sf::Vector2f scale);
    void updateGame();
    void renderGame();

    void renderAbout();

    void handleEvents();
    void updateButtons();

    void renderdef();
    void renderWin();
    void resetViewToDefault();

public:
    jeu(const char* name, int w, int h);
    ~jeu();

    void update();
    void render();
    bool running() const;
};
