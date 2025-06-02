#ifndef GAME_H
    #define GAME_H
    #include <SDL.h>
    #include <SDL_image.h>
    #include <SDL_mixer.h>
    #include <SDL_ttf.h>
    #include <iostream>
    #include <unordered_map>
    #include <random>
  
    class Game{

        public:
            void init();//initialise le jeu
            void render();//se charge d'afficher les images
            void update();//se charge de la mise à jour
            void handleEvents();//gestion des évènements
            void restartGame();//on relance le jeu
            void clean();//libérer la mémoire
        private:
            SDL_Window *window = nullptr;//pointeur vers la fenetre du jeu
            SDL_Renderer *renderer = nullptr;//pointeur vers le rendu de la fenetre
            int WIDTH = 920, HEIGHT= 600; //largeur et hauteur de la fenetre
            int  actuelTimer = 0, afterGraphicTimer = 0,fps = 30;//variables utilisés pour le timer du jeu
            bool running = true;//le boleen utilise pour maintenir la boucle du jeu
            SDL_Surface *icon = nullptr;//pointeur vers la surface qui contiendra l'icone
            SDL_Event event;//variable pour la gestion des evènemenys
            TTF_Font *font;//police
            std::unordered_map <int, bool> pressed;//sera utilisé pour la fluidité du mouvement, je peux t'assurer que ça marche

            SDL_Rect playerRect = {WIDTH - 20,HEIGHT/2 - 70,10,140};
            SDL_Rect computerRect = {10,HEIGHT/2 - 70,10,140};
            SDL_Rect ballRect = {WIDTH/2 - 15,HEIGHT/2 - 15,30,30};
            int ballXSpeed = 7, ballYSpeed = 7;//vitesse de deplacement de la plateforme
            int computerSpeed = 7;

            bool restartGameBool = false;
            int playerScore = 0, computerScore = 0;
            SDL_Rect playerScoreRect,computerScoreRect;
            SDL_Surface *playerScoreSurface = nullptr,*computerScoreSurface = nullptr;
            SDL_Texture *playerScoreTexture = nullptr,*computerScoreTexture = nullptr;

            bool endTimerIsActivated = true;
            int beginTimer = 3200;
            SDL_Rect beginTimerRect;
            SDL_Surface *beginTimerSurface = nullptr;
            SDL_Texture *beginTimerTexture = nullptr;

            Mix_Music *scored = nullptr;
            Mix_Music *collide = nullptr;
};

#endif