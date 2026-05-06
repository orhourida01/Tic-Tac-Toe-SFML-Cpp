#include <SFML/Graphics.hpp>
#include "jeu.h"
int main()
{
    // initialiser le jeu 
    jeu Jeu("TicTac 1.0.0", 1280, 700);

    //boucle de jeu
    while (Jeu.running()) {
        // update 
        Jeu.update();
        //render 
        Jeu.render();
    }
}