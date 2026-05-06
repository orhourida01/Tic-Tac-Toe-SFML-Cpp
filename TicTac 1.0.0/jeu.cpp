// jeu.cpp
#include "jeu.h"
#include <iostream>
#include <string.h>

jeu::jeu(const char* name, int w, int h) {
    vidmod.width = w;
    vidmod.height = h;
    window = new sf::RenderWindow(vidmod, name);
    if (!window) throw std::runtime_error("Failed to create window!");

    etat = etatJeu::MENU;
    init();
}

jeu::~jeu() {
    delete window;
}

void jeu::init() {
    tfont.loadFromFile("ressource/police/Robus.otf");

    // initialisation de titre 
    title.setFont(tfont);
    title.setString("TicTac");
    title.setCharacterSize(100);
    title.setFillColor(sf::Color(100,100,100));
    title.setPosition((vidmod.width - title.getLocalBounds().width) / 2.f,150.f );

    // initialisation de l'arriere plan 
    menuBackgroundTex.loadFromFile("ressource/images/menuback.png");
    menuBackground.setTexture(menuBackgroundTex);
    menuBackground.setScale(
        static_cast<float>(vidmod.width) / menuBackgroundTex.getSize().x,         //  adapter l'arriere plan  avec la fenetre
        static_cast<float>(vidmod.height) / menuBackgroundTex.getSize().y
    );
    
    lose.setScale(
        static_cast<float>(vidmod.width) / menuBackgroundTex.getSize().x,         //  adapter l'arriere plan  avec la fenetre
        static_cast<float>(vidmod.height) / menuBackgroundTex.getSize().y
    );
    winTex.loadFromFile("ressource/images/win.png");
    win.setTexture(winTex);
    win.setScale(
        static_cast<float>(vidmod.width) / menuBackgroundTex.getSize().x,         //  adapter l'arriere plan  avec la fenetre
        static_cast<float>(vidmod.height) / menuBackgroundTex.getSize().y
    );

    initMenu();
}

void jeu::initMenu() {
    menuButtons.clear();

    sf::Vector2f buttonSize(300.f, 60.f);  
    float spacing = 80.f;   // l'espace entre les buttons 
    float startY = 300.f;   
    // on initialise les button jouer , a propos et quitter dans le centre de la page de menu
    menuButtons.push_back(createButton("JOUER", { (vidmod.width - buttonSize.x) / 2.f, startY }, buttonSize));
    menuButtons.push_back(createButton("A PROPOS", { (vidmod.width - buttonSize.x) / 2.f, startY + spacing }, buttonSize));
    menuButtons.push_back(createButton("QUITTER", { (vidmod.width - buttonSize.x) / 2.f, startY + spacing * 2 }, buttonSize));
}
// Pour minimizer le code on ajout une fonction qui cree les buttons 
MenuButton jeu::createButton(const std::string& text, const sf::Vector2f& position, const sf::Vector2f& size) {
    MenuButton button;
    bfont.loadFromFile("ressource/police/Arial.ttf");
    button.shape.setSize(size);
    button.shape.setPosition(position);
    button.shape.setFillColor(normalColor);

    button.text.setFont(bfont);
    button.text.setString(text);
    button.text.setCharacterSize(30);
    button.text.setFillColor(textColor);
    button.text.setPosition(
        position.x + 
        
        (size.x - button.text.getLocalBounds().width) / 2.f,
        position.y + (size.y - button.text.getLocalBounds().height) / 2.f - 5.f
    );

    return button;
}

void jeu::update() {
    handleEvents();

    switch (etat) {
    case etatJeu::MENU:
        updateMenu();
        break;
    case etatJeu::JOUER:
        updateGame();
        break;
    case etatJeu::APROPOS:
        // Nothing special to update for now
        break;
    }
}

void jeu::render() {
    window->clear(sf::Color::Black);

    switch (etat) {
    case etatJeu::MENU:
        renderMenu();
        break;
    case etatJeu::JOUER:
        renderGame();
        break;
    case etatJeu::APROPOS:
        renderAbout();
        break;
    case etatJeu::DEF:
        resetViewToDefault();
        renderdef();
        break;
    case etatJeu::WIN:
        resetViewToDefault();
        renderWin();
        break;
    }

    window->display();
}

bool jeu::running() const {
    return window->isOpen();
}
// fonction pour manipuler les evenements
void jeu::handleEvents() {
    while (window->pollEvent(ev)) {
        if (ev.type == sf::Event::Closed)
            window->close();
        else if (ev.type == sf::Event::Resized) {
            // Always reset to default view before handling resize
            window->setView(sf::View(sf::FloatRect(0, 0, ev.size.width, ev.size.height)));

            // Update menu elements
            menuBackground.setScale(
                static_cast<float>(ev.size.width) / menuBackgroundTex.getSize().x,
                static_cast<float>(ev.size.height) / menuBackgroundTex.getSize().y
            );

            title.setPosition(
                (ev.size.width - title.getLocalBounds().width) / 2.f,
                150.f
            );

            // Update buttons
            sf::Vector2f buttonSize(300.f, 60.f);
            float spacing = 80.f;
            float startY = 300.f;

            for (size_t i = 0; i < menuButtons.size(); ++i) {
                menuButtons[i].shape.setPosition(
                    (ev.size.width - buttonSize.x) / 2.f,
                    startY + spacing * i
                );

                menuButtons[i].text.setPosition(
                    menuButtons[i].shape.getPosition().x + (buttonSize.x - menuButtons[i].text.getLocalBounds().width) / 2.f,
                    menuButtons[i].shape.getPosition().y + (buttonSize.y - menuButtons[i].text.getLocalBounds().height) / 2.f - 5.f
                );
            }
        }
    }
}

void jeu::renderdef()
{
    if (cause == loseCause::COLLISION) loseTex.loadFromFile("ressource/images/lose2.png");
    else if (cause == loseCause::TIMEOUT) loseTex.loadFromFile("ressource/images/lose.png");
    lose.setTexture(loseTex);
    window->draw(lose);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape)) {
        resetViewToDefault();
        etat = etatJeu::MENU;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space)) {
       
        initGame();
        etat = etatJeu::JOUER;
    }
}

void jeu::updateMenu() {
    sf::Vector2f mousePos = window->mapPixelToCoords(sf::Mouse::getPosition(*window));

    for (auto& button : menuButtons) {
        button.isHovered = button.shape.getGlobalBounds().contains(mousePos);
        button.shape.setFillColor(button.isHovered ? hoverColor : normalColor);
    }

    if ((ev.type == sf::Event::MouseButtonReleased && ev.mouseButton.button == sf::Mouse::Left) ||
        (ev.type == sf::Event::KeyPressed && ev.key.code == sf::Keyboard::Enter)) {

        if (menuButtons[0].isHovered) {
            etat = etatJeu::JOUER;
            initGame();
        }
        else if (menuButtons[1].isHovered) {
            etat = etatJeu::APROPOS;
        }
        else if (menuButtons[2].isHovered) {
            window->close();
        }
    }
}

void jeu::renderMenu() {
    window->draw(menuBackground);
    window->draw(title);

    for (auto& button : menuButtons) {
        window->draw(button.shape);
        window->draw(button.text);
    }
}

void jeu::initGame() {
    timerValue = 20;
    timerText.setFont(bfont);
    timerText.setCharacterSize(30);
    timerText.setFillColor(sf::Color(253, 236, 168));
    timerText.setPosition(48.f, 30.f);
    timerText.setString("20");
    TimerTex.loadFromFile("ressource/images/Timer.png");
    TimerHl.setTexture(TimerTex);
    TimerHl.setScale(0.25f, 0.25f);
    TimerHl.setPosition(1.f, 1.f);
    // loaad obstacles
    obsTex[0].loadFromFile("ressource/obstacles/obst1.png");
    obsTex[1].loadFromFile("ressource/obstacles/obst2.png");
    obsTex[2].loadFromFile("ressource/obstacles/obst3.png");
    obsTex[3].loadFromFile("ressource/obstacles/obst4.png");
    //load map
    mapTex.loadFromFile("ressource/map/map.png");
    map.setTexture(mapTex);

   map.setScale(
        static_cast<float>(vidmod.width) / mapTex.getSize().x,         //  adapter l'arriere plan  avec la fenetre
        static_cast<float>(vidmod.height) / mapTex.getSize().y
    );
    //load player
    playertex.loadFromFile("ressource/player/player v1.png");
    player.setTexture(playertex);
    player.setScale(0.04f, 0.04f);
    player.setPosition(303, 476.569);
    // shapes to specify roads
    r1.setSize(sf::Vector2f(880.f, 40.f));  // route 1
    r2.setSize(sf::Vector2f(31.f, 470.f));  // route 2
    r3.setSize(sf::Vector2f(60.f, 120.f));  // route 3
    r4.setSize(sf::Vector2f(70.f, 35.f));
    r1.setOrigin(sf::Vector2f(0.f, 0.f));
    r2.setOrigin(sf::Vector2f(0.f, 0.f));
    r3.setOrigin(sf::Vector2f(0.f, 0.f));
    r4.setOrigin(sf::Vector2f(0.f, 0.f));
    r1.setPosition(sf::Vector2f(0.f, 575.f));
    r2.setPosition(sf::Vector2f(847.f, 105.f));
    r4.setPosition(sf::Vector2f(842.f, 110.f));
    r3.setPosition(sf::Vector2f(258.f, 458.f));
    r1.setFillColor(sf::Color::Blue);
    r2.setFillColor(sf::Color::Red);
    r3.setFillColor(sf::Color::White);
    r4.setFillColor(sf::Color::Green);
   
    
    sf::Sprite o1 = createobst(obsTex[3], sf::Vector2f(150.f,550.f), sf::Vector2f(0.08, 0.08));
    obstacles.push_back(o1);
    sf::Sprite o2 = createobst(obsTex[3], sf::Vector2f(150.f, 593.f), sf::Vector2f(0.08, 0.08) );
    obstacles.push_back(o2);
    sf::Sprite o3 = createobst(obsTex[2], sf::Vector2f(870.f, 510.f), sf::Vector2f(0.05, 0.05));
    obstacles.push_back(o3);
    sf::Sprite o4 = createobst(obsTex[2], sf::Vector2f(895.f, 300.f), sf::Vector2f(0.05, 0.05));
    o4.rotate(90.f);
    obstacles.push_back(o4);
    sf::Sprite o5 = createobst(obsTex[2], sf::Vector2f(748.f, 602.f), sf::Vector2f(0.05, 0.05));
    o5.rotate(90.f);
    obstacles.push_back(o5);
    sf::Sprite o6 = createobst(obsTex[3], sf::Vector2f(860.f, 485.f), sf::Vector2f(0.07, 0.07));
    o6.rotate(180.f);
    obstacles.push_back(o6);
    sf::Sprite o7 = createobst(obsTex[1], sf::Vector2f(834.f, 232.f), sf::Vector2f(0.07, 0.07));
    obstacles.push_back(o7);
    sf::Sprite o8 = createobst(obsTex[1], sf::Vector2f(855.f, 232.f), sf::Vector2f(0.07, 0.07));
    obstacles.push_back(o8);
    sf::Sprite o9 = createobst(obsTex[1], sf::Vector2f(875.f, 232.f), sf::Vector2f(0.07, 0.07));
    obstacles.push_back(o9);
    sf::Sprite o10 = createobst(obsTex[2], sf::Vector2f(860.f, 300.f), sf::Vector2f(0.05, 0.05));
    o10.rotate(90.f);
    obstacles.push_back(o10);
    sf::Sprite o11 = createobst(obsTex[0], sf::Vector2f(860.f, 268.f), sf::Vector2f(0.08, 0.08));
    obstacles.push_back(o11);
    sf::Sprite o12 = createobst(obsTex[1], sf::Vector2f(836.f, 374.f), sf::Vector2f(0.07, 0.07));
    obstacles.push_back(o12);
    sf::Sprite o13 = createobst(obsTex[1], sf::Vector2f(870.f, 405.f), sf::Vector2f(0.07, 0.07));
    obstacles.push_back(o13);
    sf::Sprite o14 = createobst(obsTex[2], sf::Vector2f(545.f, 588.f), sf::Vector2f(0.05, 0.05));
    o14.rotate(-90.f);
    obstacles.push_back(o14);
    sf::Sprite o15 = createobst(obsTex[2], sf::Vector2f(664.f, 588.f), sf::Vector2f(0.05, 0.05));
    o15.rotate(-90.f);
    obstacles.push_back(o15);
    sf::Sprite o16 = createobst(obsTex[3], sf::Vector2f(493.f, 600.f), sf::Vector2f(0.07, 0.07));
    o16.rotate(90.f);
    obstacles.push_back(o16);
    sf::Sprite o17 = createobst(obsTex[0], sf::Vector2f(789.f, 568.f), sf::Vector2f(0.08, 0.08));
    obstacles.push_back(o17);
    sf::Sprite o18 = createobst(obsTex[0], sf::Vector2f(842.f, 607.f), sf::Vector2f(0.08, 0.08));
    obstacles.push_back(o18);
    sf::Sprite o19 = createobst(obsTex[1], sf::Vector2f(607.f, 602.f), sf::Vector2f(0.07, 0.07));
    o19.rotate(90.f);
    obstacles.push_back(o19);
    sf::Sprite o20 = createobst(obsTex[1], sf::Vector2f(430.f, 567.f), sf::Vector2f(0.07, 0.07));
    o20.rotate(90.f);
    obstacles.push_back(o20);
    sf::Sprite o21 = createobst(obsTex[1], sf::Vector2f(390.f, 604.f), sf::Vector2f(0.07, 0.07));
    o21.rotate(90.f);
    obstacles.push_back(o21);
    sf::Sprite o22 = createobst(obsTex[1], sf::Vector2f(390.f, 582.f), sf::Vector2f(0.07, 0.07));
    o22.rotate(90.f);
    obstacles.push_back(o22);
    sf::Sprite o23 = createobst(obsTex[3], sf::Vector2f(600.f, 590.f), sf::Vector2f(0.07, 0.07));
    o23.rotate(-90.f);
    obstacles.push_back(o23);
    
    

    // Set the view centered on the player and zoom in
    view.setSize(static_cast<float>(vidmod.width), static_cast<float>(vidmod.height));
    view.setCenter(player.getPosition());
    hudView = (window->getDefaultView());
   view.zoom(0.15f);
}

sf::Sprite jeu::createobst(sf::Texture& obstx, sf::Vector2f pos, sf::Vector2f scale)
{
    sf::Sprite obs;
    obs.setTexture(obstx);
    obs.setPosition(pos);
    obs.setScale(scale);
    return obs;
}

void jeu::updateGame() {
    float speed = 150.f;
    float deltaTime = clock.restart().asSeconds();  // Add clock as a member if not already

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) {
        playertex.loadFromFile("ressource/player/player v4.png");
        player.setTexture(playertex);
        player.move(0, -speed * deltaTime);
    }
        
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) {
        playertex.loadFromFile("ressource/player/player v3.png");
        player.setTexture(playertex);

        player.move(0, speed * deltaTime);
        std::cout << " (" << player.getPosition().x << "," << player.getPosition().y << ")" << std::endl;
    }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
            playertex.loadFromFile("ressource/player/player v1.png");
            player.setTexture(playertex);
            player.move(-speed * deltaTime, 0);
            std::cout << " (" << player.getPosition().x << "," << player.getPosition().y << ")" << std::endl;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
            playertex.loadFromFile("ressource/player/player v2.png");
            player.setTexture(playertex);
            player.move(speed * deltaTime, 0);
            std::cout << " (" << player.getPosition().x << "," << player.getPosition().y << ")" << std::endl;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space) && !isJumping) {
            isJumping = true;
            jumpClock.restart();
            player.setScale(0.06f, 0.06f);  // Zoom effect
        }

        if (isJumping && jumpClock.getElapsedTime().asSeconds() > jumpDuration) {
            isJumping = false;
            player.setScale(0.04f, 0.04f);  // Reset scale
        }
        sf::FloatRect playerBounds = player.getGlobalBounds();
        playerBounds.left += playerBounds.width * 0.1f;
        playerBounds.width *= 0.7f;
        playerBounds.top += playerBounds.height * 0.1f;
        playerBounds.height *= 0.7f;

        for (const auto& obs : obstacles) {
            if (playerBounds.intersects(obs.getGlobalBounds())) {
                if (!isJumping) {
                    resetViewToDefault();
                    cause = loseCause::COLLISION;
                    etat = etatJeu::DEF;
                }
            }
        }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape)) {
        resetViewToDefault();
        etat = etatJeu::MENU;
    }
     // Update camera to follow the player
    sf::Vector2f pos = player.getPosition();
    sf::Vector2f ps2 = player.getPosition();
    sf::Vector2f halfView(view.getSize().x / 2.f, view.getSize().y / 2.f);
    sf::Vector2f size(player.getGlobalBounds().width, player.getGlobalBounds().height);
    // shapes pour preciser la route
    //---//
    

    float mapWidth = static_cast<float>(mapTex.getSize().x) * map.getScale().x;
    float mapHeight = static_cast<float>(mapTex.getSize().y) * map.getScale().y;

    // Clamp X and Y
    pos.x = std::max(halfView.x, std::min(pos.x, mapWidth - halfView.x));
    pos.y = std::max(halfView.y, std::min(pos.y, mapHeight - halfView.y));

    if (ps2.x < 0)
        ps2.x = 0;
    else if (ps2.x + size.x > mapWidth)
        ps2.x = mapWidth - size.x;

    // Clamp Y
    if (ps2.y < 0)
        ps2.y = 0;
    else if (ps2.y + size.y > mapHeight)
        ps2.y = mapHeight - size.y;
    
    player.setPosition(ps2);
    sf::FloatRect playerBound = player.getGlobalBounds();

    bool onRoad = r1.getGlobalBounds().intersects(playerBound) ||
        r2.getGlobalBounds().intersects(playerBound) ||
        r3.getGlobalBounds().intersects(playerBound);

    if (!onRoad) {
        resetViewToDefault();
        cause = loseCause::COLLISION;
        etat = etatJeu::DEF;
    }
    if (player.getGlobalBounds().intersects(r4.getGlobalBounds())) {
        resetViewToDefault();
        etat = etatJeu::WIN;
    }
    if (timerClock.getElapsedTime().asSeconds() >= 1.0f) {
        timerValue--;
        timerClock.restart();

        if (timerValue == 0) {
            cause = loseCause::TIMEOUT;
            etat = etatJeu::DEF;
        }
        timerText.setString((timerValue < 10 ? "0" : "") + std::to_string(timerValue));
    }
    view.setCenter(pos);
    window->setView(view);
}


void jeu::renderGame() { 
    window->setView(view);
    window->draw(r1); window->draw(r2); window->draw(r3);
    window->draw(map);  window->draw(r4);
   for (const auto& obs : obstacles) window->draw(obs);
    window->draw(player);

    window->setView(hudView); 
    window->draw(TimerHl);// This keeps timer from zooming
    window->draw(timerText);
}

void jeu::renderAbout() {
    sf::Text aboutText("About this game... \nPress ESC to return", bfont, 30);
    aboutText.setPosition(100, 100);
    window->draw(aboutText);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape)) {
        etat = etatJeu::MENU;
    }
}
void jeu::renderWin() {
    window->draw(win);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape)) {
        resetViewToDefault();
        etat = etatJeu::MENU;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space)) {
        initGame();
        etat = etatJeu::JOUER;
    }
}
void jeu::resetViewToDefault() {
    view = window->getDefaultView();  // Reset the game view
    view.zoom(1.0f);  // Reset zoom level
    window->setView(view);  // Apply the reset view
}