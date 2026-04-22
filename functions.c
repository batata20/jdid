#include "game.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

/* ================================================================== */
/* 1. renderSurface                                                     */
/*    Uploads a surface to the renderer and draws it.                  */
/*    When surface == NULL, fills destRect with the current draw color  */
/*    (replaces the old renderFillRect + SDL_DrawRect helpers).        */
/* ================================================================== */
void renderSurface(SDL_Renderer *renderer,
                   SDL_Surface  *surface,
                   SDL_Rect     *srcRect,
                   SDL_Rect     *destRect)
{
    if(!surface) {
        SDL_RenderFillRect(renderer, destRect);
        return;
    }

    SDL_Texture *tex = SDL_CreateTextureFromSurface(renderer, surface);
    if(!tex) return;

    SDL_Rect dst;
    if(destRect) {
        dst = *destRect;
    } else {
        dst.x = 0; dst.y = 0;
        dst.w = srcRect ? srcRect->w : surface->w;
        dst.h = srcRect ? srcRect->h : surface->h;
    }

    SDL_RenderCopy(renderer, tex, srcRect, &dst);
    SDL_DestroyTexture(tex);
}

/* ================================================================== */
/* 2. initBackground                                                    */
/*    Loads or procedurally generates both world backgrounds and sets  */
/*    up both cameras. Absorbs generateBackground1/2,                  */
/*    generateBackgroundForLevel, and afficherBackground.              */
/* ================================================================== */
void initBackground(Background *B)
{
    /* --- level-1 background: sky + grass --- */
    SDL_Surface *bg1 = IMG_Load("background.jpg");
    if(!bg1) {
        bg1 = SDL_CreateRGBSurface(0, WORLD_WIDTH, WORLD_HEIGHT, 32, 0,0,0,0);
        SDL_FillRect(bg1, NULL, SDL_MapRGB(bg1->format, 135, 206, 235));
        SDL_Rect ground = {0, WORLD_HEIGHT-100, WORLD_WIDTH, 100};
        SDL_FillRect(bg1, &ground, SDL_MapRGB(bg1->format, 34, 139, 34));
        SDL_Rect line; line.h = 2; line.w = WORLD_WIDTH;
        for(int y = 0; y < WORLD_HEIGHT; y += 100) {
            line.y = y;
            SDL_FillRect(bg1, &line, SDL_MapRGB(bg1->format, 255, 255, 255));
        }
        line.w = 2; line.h = WORLD_HEIGHT;
        for(int x = 0; x < WORLD_WIDTH; x += 100) {
            line.x = x;
            SDL_FillRect(bg1, &line, SDL_MapRGB(bg1->format, 200, 200, 200));
        }
    }

    /* --- level-2 background: night + dirt --- */
    SDL_Surface *bg2 = IMG_Load("background2.jpg");
    if(!bg2) {
        bg2 = SDL_CreateRGBSurface(0, WORLD_WIDTH, WORLD_HEIGHT, 32, 0,0,0,0);
        SDL_FillRect(bg2, NULL, SDL_MapRGB(bg2->format, 25, 25, 112));
        SDL_Rect ground = {0, WORLD_HEIGHT-100, WORLD_WIDTH, 100};
        SDL_FillRect(bg2, &ground, SDL_MapRGB(bg2->format, 139, 69, 19));
        SDL_Rect line; line.h = 2; line.w = WORLD_WIDTH;
        for(int y = 0; y < WORLD_HEIGHT; y += 100) {
            line.y = y;
            SDL_FillRect(bg2, &line, SDL_MapRGB(bg2->format, 200, 200, 200));
        }
        line.w = 2; line.h = WORLD_HEIGHT;
        for(int x = 0; x < WORLD_WIDTH; x += 100) {
            line.x = x;
            SDL_FillRect(bg2, &line, SDL_MapRGB(bg2->format, 100, 100, 100));
        }
    }

    B->image1 = bg1;
    B->image2 = bg2;

    B->camera1.x = 0; B->camera1.y = 0;
    B->camera1.w = HALF_WIDTH; B->camera1.h = SCREEN_HEIGHT;

    B->camera2.x = WORLD_WIDTH  - HALF_WIDTH;
    B->camera2.y = WORLD_HEIGHT - SCREEN_HEIGHT;
    B->camera2.w = HALF_WIDTH; B->camera2.h = SCREEN_HEIGHT;

    B->posEcran2.x = HALF_WIDTH;
    B->posEcran2.y = 0;
}

/* Called by checkLevelUp when swapping the background on level-up.   */
SDL_Surface* generateBackgroundForLevel(int level, int playerNum)
{
    (void)playerNum;
    SDL_Surface *bg = SDL_CreateRGBSurface(0, WORLD_WIDTH, WORLD_HEIGHT, 32, 0,0,0,0);

    if(level == 2) {
        SDL_FillRect(bg, NULL, SDL_MapRGB(bg->format, 25, 25, 112));
        SDL_Rect ground = {0, WORLD_HEIGHT-100, WORLD_WIDTH, 100};
        SDL_FillRect(bg, &ground, SDL_MapRGB(bg->format, 139, 69, 19));
        SDL_Rect line; line.h = 2; line.w = WORLD_WIDTH;
        for(int y = 0; y < WORLD_HEIGHT; y += 100) {
            line.y = y;
            SDL_FillRect(bg, &line, SDL_MapRGB(bg->format, 200, 200, 200));
        }
        line.w = 2; line.h = WORLD_HEIGHT;
        for(int x = 0; x < WORLD_WIDTH; x += 100) {
            line.x = x;
            SDL_FillRect(bg, &line, SDL_MapRGB(bg->format, 100, 100, 100));
        }
    } else {
        SDL_FillRect(bg, NULL, SDL_MapRGB(bg->format, 135, 206, 235));
        SDL_Rect ground = {0, WORLD_HEIGHT-100, WORLD_WIDTH, 100};
        SDL_FillRect(bg, &ground, SDL_MapRGB(bg->format, 34, 139, 34));
        SDL_Rect line; line.h = 2; line.w = WORLD_WIDTH;
        for(int y = 0; y < WORLD_HEIGHT; y += 100) {
            line.y = y;
            SDL_FillRect(bg, &line, SDL_MapRGB(bg->format, 255, 255, 255));
        }
        line.w = 2; line.h = WORLD_HEIGHT;
        for(int x = 0; x < WORLD_WIDTH; x += 100) {
            line.x = x;
            SDL_FillRect(bg, &line, SDL_MapRGB(bg->format, 200, 200, 200));
        }
    }
    return bg;
}

/* afficherBackground kept for ABI completeness (not called by main). */
void afficherBackground(Background *B, SDL_Surface *screen) {
    SDL_BlitSurface(B->image1, &B->camera1, screen, NULL);
    SDL_BlitSurface(B->image2, &B->camera2, screen, &B->posEcran2);
}

/* ================================================================== */
/* 3. initJoueur                                                        */
/*    Creates a solid-colour player sprite and initialises all fields. */
/*    Absorbs generatePlayerColor.                                     */
/* ================================================================== */
void initJoueur(Joueur *J, int x, int y, int r, int g, int b)
{
    SDL_Surface *p = SDL_CreateRGBSurface(0, 40, 60, 32, 0,0,0,0);
    SDL_FillRect(p, NULL, SDL_MapRGB(p->format, r, g, b));

    J->image       = p;
    J->pos.x       = x;  J->pos.y = y;
    J->pos.w       = J->image->w; J->pos.h = J->image->h;
    J->speed       = 5;  J->score = 0; J->direction = 0;
    J->level       = 1;
    J->levelUp     = 0;
    J->levelUpTime = 0;
}

/* ================================================================== */
/* 4. scrolling                                                         */
/*    Moves the camera for numBack (1 or 2) one step in direction      */
/*    (0=right 1=left 2=up 3=down). Returns 1 if camera moved.        */
/* ================================================================== */
int scrolling(Background *B, int direction, int numBack, SDL_Rect *posJoueur)
{
    (void)posJoueur;
    int scrolled = 0;
    SDL_Rect *cam = (numBack == 1) ? &B->camera1 : &B->camera2;
    int step = 5;
    if      (direction==0){ if(cam->x+cam->w < WORLD_WIDTH ){ cam->x+=step; scrolled=1; } }
    else if (direction==1){ if(cam->x > 0                  ){ cam->x-=step; scrolled=1; } }
    else if (direction==2){ if(cam->y > 0                  ){ cam->y-=step; scrolled=1; } }
    else if (direction==3){ if(cam->y+cam->h < WORLD_HEIGHT){ cam->y+=step; scrolled=1; } }
    return scrolled;
}

/* ================================================================== */
/* 5. initGuide                                                         */
/*    Builds the guide surface with a dark background, white border,   */
/*    and the level tip text. Positions it at the bottom-left.         */
/*    Absorbs buildGuideSurface, SDL_DrawRect, updateGuide,            */
/*    afficherGuide, and saveScore.                                    */
/* ================================================================== */
void initGuide(GuideWindow *G, TTF_Font *font, int level)
{
    /* (re)build the surface */
    if(G->surface) SDL_FreeSurface(G->surface);
    G->surface = SDL_CreateRGBSurface(0, 300, 50, 32, 0,0,0,0);
    SDL_FillRect(G->surface, NULL, SDL_MapRGB(G->surface->format, 20, 20, 20));

    /* white border (was SDL_DrawRect) */
    Uint32 w32 = SDL_MapRGB(G->surface->format, 255, 255, 255);
    SDL_Rect top    = {0,   0,   300, 2 };
    SDL_Rect bottom = {0,   48,  300, 2 };
    SDL_Rect left   = {0,   0,   2,   50};
    SDL_Rect right  = {298, 0,   2,   50};
    SDL_FillRect(G->surface, &top,    w32);
    SDL_FillRect(G->surface, &bottom, w32);
    SDL_FillRect(G->surface, &left,   w32);
    SDL_FillRect(G->surface, &right,  w32);

    /* tip text */
    SDL_Color white = {255, 255, 255, 255};
    int idx = level - 1;
    if(idx < 0) idx = 0;
    if(idx >= MAX_LEVELS) idx = MAX_LEVELS - 1;
    SDL_Surface *text = TTF_RenderText_Solid(font, LEVEL_TIPS[idx], white);
    if(text) {
        SDL_Rect pos = {8, 13, 0, 0};
        SDL_BlitSurface(text, NULL, G->surface, &pos);
        SDL_FreeSurface(text);
    }

    G->pos.x = 10;
    G->pos.y = SCREEN_HEIGHT - 60;
    G->pos.w = 300;
    G->pos.h = 50;
}

/* Thin wrappers so main.c and checkLevelUp need no changes. */
void updateGuide(GuideWindow *G, TTF_Font *font, int level) {
    initGuide(G, font, level);
}

void afficherGuide(GuideWindow *G, SDL_Renderer *renderer) {
    if(G->visible && G->surface) {
        SDL_Rect dst = {G->pos.x, G->pos.y, G->surface->w, G->surface->h};
        renderSurface(renderer, G->surface, NULL, &dst);
    }
}

void saveScore(char *name, int score) {
    FILE *f = fopen("highscores.txt", "a");
    if(f) { fprintf(f, "Name: %s | Score: %d\n", name, score); fclose(f); }
}

/* ================================================================== */
/* 6. checkLevelUp                                                      */
/*    Enforces world-boundary walls, detects the top-edge level-up     */
/*    trigger, respawns the player, swaps the background, re-centres   */
/*    the camera, updates the guide tip, and clears the banner after   */
/*    2 seconds.                                                        */
/* ================================================================== */
void checkLevelUp(Joueur *J, Background *B, int playerNum,
                  TTF_Font *font, GuideWindow *guide)
{
    /* walls */
    if(J->pos.x < 0)                             J->pos.x = 0;
    if(J->pos.x > WORLD_WIDTH  - J->image->w)    J->pos.x = WORLD_WIDTH  - J->image->w;
    if(J->pos.y > WORLD_HEIGHT - J->image->h)    J->pos.y = WORLD_HEIGHT - J->image->h;

    /* level-up: top edge */
    if(J->pos.y <= 0 && !J->levelUp) {
        if(J->level < MAX_LEVELS) {
            J->level++;
            J->levelUp     = 1;
            J->levelUpTime = SDL_GetTicks();

            J->pos.x = WORLD_WIDTH  / 2 - J->image->w / 2;
            J->pos.y = WORLD_HEIGHT / 2 - J->image->h / 2;

            SDL_Surface **bgTarget = (playerNum == 1) ? &B->image1 : &B->image2;
            SDL_FreeSurface(*bgTarget);
            *bgTarget = generateBackgroundForLevel(J->level, playerNum);

            SDL_Rect *cam = (playerNum == 1) ? &B->camera1 : &B->camera2;
            cam->x = J->pos.x - cam->w / 2;
            cam->y = J->pos.y - cam->h / 2;
            if(cam->x < 0) cam->x = 0;
            if(cam->y < 0) cam->y = 0;
            if(cam->x + cam->w > WORLD_WIDTH)  cam->x = WORLD_WIDTH  - cam->w;
            if(cam->y + cam->h > WORLD_HEIGHT) cam->y = WORLD_HEIGHT - cam->h;

            updateGuide(guide, font, J->level);
            printf("Player %d -> Level %d!\n", playerNum, J->level);

        } else {
            J->pos.y = 0;   /* top is a wall at max level */
        }
    }

    /* clear the level-up banner after 2 s */
    if(J->levelUp && SDL_GetTicks() - J->levelUpTime > 2000)
        J->levelUp = 0;
}
