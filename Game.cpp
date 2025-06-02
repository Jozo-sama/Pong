#include "Game.h"

void Game:: init(){

    SDL_Init(SDL_INIT_VIDEO);//initialisation de la SDL
    
    window = SDL_CreateWindow("Pong", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, SDL_WINDOW_SHOWN);//creation de la fenetre du jeu
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);//creation du rendu pour pouvoir afficher les images
    TTF_Init();//initalisation de SDLttf pour pouvoir afficher les textes

    icon = IMG_Load("Graphics/icon.png");//chargement de l'icone de la fenetre
    SDL_SetWindowIcon(window,icon);//affichage de l'icone de la fenetre
    font = TTF_OpenFont("Font/pong-score.otf",60);
    Mix_OpenAudio(44100,MIX_DEFAULT_FORMAT,2,2048);
    scored = Mix_LoadMUS("Sounds/score.ogg");
    collide = Mix_LoadMUS("Sounds/pong.ogg");
    //placer la balle à une position aléatoire
    ballRect.y = rand() % 571;//entre 0 et 570
    int i = -1 + rand() % 3;
    int j = -1 + rand() % 3;
    if(i <= 0){
        ballXSpeed = -7;
    }
    if(j <= 0){
        ballYSpeed = -7;
    }
}


void Game:: render(){
    SDL_SetRenderDrawColor(renderer,0,0,0,0);//changer la couleur utilisé pour peindre en noir
    SDL_RenderClear(renderer);//peint la fenetre du jeu en noir
    SDL_SetRenderDrawColor(renderer,255,255,255,255);//change la couleur en blanc
    SDL_RenderDrawLine(renderer,WIDTH/2,0,WIDTH/2,HEIGHT);
    std::string scoreText = ""+std::to_string(computerScore);
    computerScoreSurface = TTF_RenderText_Blended(font,scoreText.c_str(),{255,255,255});
    computerScoreTexture = SDL_CreateTextureFromSurface(renderer,computerScoreSurface);
    int textW = 0, textH = 0;
    SDL_QueryTexture(computerScoreTexture, NULL, NULL, &textW, &textH);
    computerScoreRect = {WIDTH/4 - textW, 20, textW, textH};
    scoreText = ""+std::to_string(playerScore);
    playerScoreSurface = TTF_RenderText_Blended(font,scoreText.c_str(),{255,255,255});
    playerScoreTexture = SDL_CreateTextureFromSurface(renderer,playerScoreSurface);
    textW = 0, textH = 0;
    SDL_QueryTexture(playerScoreTexture, NULL, NULL, &textW, &textH);
    playerScoreRect = {(WIDTH/4) * 3 + textW, 20, textW, textH};
    SDL_RenderCopy(renderer,computerScoreTexture,NULL,&computerScoreRect);
    SDL_RenderCopy(renderer,playerScoreTexture,NULL,&playerScoreRect);
    SDL_FreeSurface(computerScoreSurface);
    SDL_FreeSurface(playerScoreSurface);
    if(endTimerIsActivated){
        int temps = beginTimer/800;
        scoreText = "" + std::to_string(temps);
        beginTimerSurface = TTF_RenderText_Blended(font,scoreText.c_str(),{255,255,255});
        beginTimerTexture = SDL_CreateTextureFromSurface(renderer,beginTimerSurface);
        SDL_QueryTexture(beginTimerTexture,NULL,NULL,&textW,&textH);
        beginTimerRect = {WIDTH/2 - 15,HEIGHT/2 - textH/2,textW,textH};
        SDL_RenderCopy(renderer,beginTimerTexture,NULL,&beginTimerRect);
        SDL_FreeSurface(beginTimerSurface);
        SDL_DestroyTexture(beginTimerTexture);
    }
    SDL_DestroyTexture(computerScoreTexture);
    SDL_DestroyTexture(playerScoreTexture);
    if(!endTimerIsActivated)//on n'affiche pas la boule quand on est en train de faire le decompte
        SDL_RenderFillRect(renderer,&ballRect);
    SDL_RenderFillRect(renderer,&computerRect);
    SDL_RenderFillRect(renderer,&playerRect);
    SDL_RenderPresent(renderer);
}

void Game::handleEvents(){
    while(SDL_PollEvent(&event)){
        switch(event.type){
            case SDL_KEYDOWN://cette technique rend les déplacements du joueur effectivement plus fluide
                pressed[event.key.keysym.sym] = true;//on enregistre dans notre dictionnaire la touche qui a été appuyée et sa valeur
                break;
            case SDL_KEYUP:
                pressed[event.key.keysym.sym] = false;//on enregistre la touche qui a été touche et sa valeur
                break;
            case SDL_QUIT://lorsque l'utilisateur clique sur la croix, on quitte de le jeu
                running = false;
                break;
        }
    }
}

void Game:: update(){
    while(running){//la boucle du jeu
        actuelTimer = SDL_GetTicks();//on recupere le temps actuel
        if(actuelTimer-afterGraphicTimer >= fps){//le timer du jeu
            render();//on affiche le rendu
            handleEvents();//gestion des appuis clavier
            if(!endTimerIsActivated){
                ballRect.x += ballXSpeed;//mise a jour de la position de la balle
                ballRect.y += ballYSpeed;//mise à jour de la position de la balle
                if(SDL_HasIntersection(&computerRect,&ballRect)){
                    ballXSpeed = 7;
                    Mix_PlayMusic(collide,0);
                }
                else if(SDL_HasIntersection(&playerRect,&ballRect)){
                    ballXSpeed = -7;
                    Mix_PlayMusic(collide,0);
                }
                else if(ballRect.y <= 0){
                    ballYSpeed = 7;
                    
                }
                else if(ballRect.y >= HEIGHT - ballRect.h){//le joueur a perdu
                    ballYSpeed = -7;
                }
                if(computerRect.y < ballRect.y && ballRect.x < WIDTH/2 && ballXSpeed < 0 && computerRect.y <= HEIGHT - computerRect.h){//on ne bouge la plateforme du computer que lorsque la balle vient vers la plateforme et se trouve du côté gauche de la fenetre
                    computerRect.y += computerSpeed;
                }
                else if(computerRect.y > ballRect.y && ballRect.x < WIDTH/2 && ballXSpeed < 0 && computerRect.y >= 0){//on ne bouge la plateforme du computer que lorsque la balle vient vers la plateforme et se trouve du côté gauche de la fenetre
                    computerRect.y -= computerSpeed;
                }
                if(ballRect.x <= 0){//le joueur a gagné
                    restartGameBool = true;
                    playerScore++;
                    Mix_PlayMusic(scored,0);
                }
                if(ballRect.x >= WIDTH){//le joueur a perdu
                    restartGameBool = true;
                    computerScore++;
                    Mix_PlayMusic(scored,0);
                }
                
                if(pressed[SDLK_UP] == true){
                    if(playerRect.y >= 0)//plateforme toujours dans la fenetre
                        playerRect.y -= 10;//monter la plateforme du haut
                }
                else if(pressed[SDLK_DOWN] == true){
                    if(playerRect.y <= HEIGHT-playerRect.h)//plateforme toujours dans la fenetre
                        playerRect.y += 10;//descendre la plateforme du bas
                }
            }
            if(endTimerIsActivated){//on decompte
                beginTimer -= fps;
            }
            if(beginTimer <= 0){
                endTimerIsActivated = false;
            }
            
            restartGame();
            afterGraphicTimer = actuelTimer;
        }
    }
}

void Game::restartGame(){//on recommence le jeu
    if(restartGameBool){//si le booleen est vrai
        //on recentralise la position les plateformes
        computerRect.y = HEIGHT/2 - 70;
        playerRect.y = HEIGHT/2 - 70;
        ballRect.x = WIDTH/2 - 15;
        ballRect.y = rand() % 571;//entre 0 et 570
        int i = -1 + rand() % 3;
        int j = -1 + rand() % 3;
        if(i <= 0){
            ballXSpeed = -7;
        }
        if(j <= 0){
            ballYSpeed = -7;
        }
        restartGameBool = false;
        endTimerIsActivated = true;
        beginTimer = 3200;
    }
}

void Game:: clean(){
    SDL_DestroyWindow(window);//detruit la fenetre
    SDL_DestroyRenderer(renderer);//detruit le rendu
    SDL_FreeSurface(computerScoreSurface);
    SDL_FreeSurface(playerScoreSurface);
    SDL_FreeSurface(beginTimerSurface);
    SDL_DestroyTexture(computerScoreTexture);
    SDL_DestroyTexture(playerScoreTexture);
    SDL_DestroyTexture(beginTimerTexture);
    Mix_FreeMusic(scored);
    Mix_FreeMusic(collide);
    Mix_CloseAudio();
    SDL_FreeSurface(icon);//detruit la surface
    TTF_CloseFont(font);
    SDL_Quit();//on quitte la SDL
}

