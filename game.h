#ifndef GAME_H
#define GAME_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_mixer.h>

#define SCREEN_WIDTH  800
#define SCREEN_HEIGHT 600
#define HALF_WIDTH    400
#define WORLD_WIDTH   2000
#define WORLD_HEIGHT  1500

#define MAX_LEVELS 2

static const char *LEVEL_TIPS[MAX_LEVELS] = {
    "Tip: Reach the TOP to advance!",
    "Tip: You reached Level 2, well done!"
};

/* ---------- structs ---------- */

typedef struct {
    SDL_Surface *image1;
    SDL_Surface *image2;
    SDL_Rect     camera1;
    SDL_Rect     camera2;
    SDL_Rect     posEcran2;
} Background;

typedef struct {
    SDL_Surface *image;
    SDL_Rect     pos;
    SDL_Rect     posEcran;
    int          speed;
    int          score;
    int          direction;
    int          level;
    int          levelUp;
    Uint32       levelUpTime;
} Joueur;

typedef struct {
    SDL_Surface *surface;
    SDL_Rect     pos;
    int          visible;
} GuideWindow;

/* ---------- the 6 core functions ---------- */

void         renderSurface(SDL_Renderer *renderer, SDL_Surface *surface,
                           SDL_Rect *srcRect, SDL_Rect *destRect);

void         initBackground(Background *B);

void         initJoueur(Joueur *J, int x, int y, int r, int g, int b);

int          scrolling(Background *B, int direction, int numBack,
                       SDL_Rect *posJoueur);

void         initGuide(GuideWindow *G, TTF_Font *font, int level);

void         checkLevelUp(Joueur *J, Background *B, int playerNum,
                          TTF_Font *font, GuideWindow *guide);

/* ---------- thin wrappers (one-liners in functions.c) ---------- */

void         updateGuide(GuideWindow *G, TTF_Font *font, int level);
void         afficherGuide(GuideWindow *G, SDL_Renderer *renderer);
void         saveScore(char *name, int score);
SDL_Surface *generateBackgroundForLevel(int level, int playerNum);
void         afficherBackground(Background *B, SDL_Surface *screen);

#endif /* GAME_H */
