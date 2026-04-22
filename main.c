#include "game.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ------------------------------------------------------------------ */
/* Render a text string at (x, y) using the renderer                   */
/* ------------------------------------------------------------------ */
static void renderText(SDL_Renderer *renderer, TTF_Font *font,
                       const char *str, SDL_Color color, int x, int y)
{
    if(!font || !str) return;
    SDL_Surface *surf = TTF_RenderText_Solid(font, str, color);
    if(!surf) return;
    SDL_Rect dst = {x, y, surf->w, surf->h};
    renderSurface(renderer, surf, NULL, &dst);
    SDL_FreeSurface(surf);
}

/* ------------------------------------------------------------------ */
/* Text width helper (to centre text)                                  */
/* ------------------------------------------------------------------ */
static int textWidth(TTF_Font *font, const char *str) {
    int w = 0;
    if(font && str) TTF_SizeText(font, str, &w, NULL);
    return w;
}

/* ------------------------------------------------------------------ */
/* Player name input screen                                             */
/* ------------------------------------------------------------------ */
static void inputPlayerName(char *name, SDL_Window *window,
                             SDL_Renderer *renderer, TTF_Font *font)
{
    (void)window;
    SDL_Event event;
    int done = 0, len = 0;
    SDL_Color white = {255, 255, 255, 255};
    name[0] = '\0';

    SDL_StartTextInput();
    while(!done) {
        SDL_WaitEvent(&event);
        if(event.type == SDL_QUIT) exit(0);

        if(event.type == SDL_KEYDOWN) {
            SDL_Keycode sym = event.key.keysym.sym;
            if(sym == SDLK_RETURN)    { if(len > 0) done = 1; }
            else if(sym == SDLK_BACKSPACE) {
                if(len > 0) { len--; name[len] = '\0'; }
            }
        }
        /* SDL2 text input – handles shift/caps/layout automatically */
        if(event.type == SDL_TEXTINPUT) {
            const char *txt = event.text.text;
            for(int i = 0; txt[i] && len < 19; i++) {
                char c = txt[i];
                if((c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>='0'&&c<='9')) {
                    name[len++] = c;
                    name[len]   = '\0';
                }
            }
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        renderText(renderer, font, "Enter Your Name & Press ENTER:",
                   white, 200, 250);
        renderText(renderer, font, name, white, 200, 300);
        SDL_RenderPresent(renderer);
    }
    SDL_StopTextInput();
}

/* ------------------------------------------------------------------ */
/* "Next Level!" banner                                                 */
/* ------------------------------------------------------------------ */
static void drawNextLevelBanner(SDL_Renderer *renderer, TTF_Font *font,
                                int x_offset, int width, int level)
{
    char buf[32];
    sprintf(buf, "Next Level! (Lv %d)", level);
    SDL_Color yellow = {255, 220, 0, 255};

    /* measure text to centre it */
    int tw = textWidth(font, buf);
    int th = 0;
    if(font) TTF_SizeText(font, buf, NULL, &th);

    int tx = x_offset + (width - tw) / 2;
    int ty = SCREEN_HEIGHT / 2 - th / 2;

    /* backing rectangle */
    SDL_Rect backing = {tx - 10, ty - 8, tw + 20, th + 16};
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderFillRect(renderer, &backing);

    renderText(renderer, font, buf, yellow, tx, ty);
}

/* ------------------------------------------------------------------ */
/* main                                                                 */
/* ------------------------------------------------------------------ */
int main(int argc, char *argv[]) {
    (void)argc; (void)argv;

    SDL_Window   *window   = NULL;
    SDL_Renderer *renderer = NULL;
    SDL_Event     event;
    int           continuer = 1;
    int           input[SDL_NUM_SCANCODES] = {0};
    char          playerName[20] = "Player";
    Mix_Music    *music = NULL;
    GuideWindow   guide;
    Uint32        startTime, currentTime = 0;
    char          timeText[20];
    TTF_Font     *font = NULL;
    SDL_Color     textColor = {255, 255, 255, 255};
    int           splitMode = 0;

    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO);
    TTF_Init();
    IMG_Init(IMG_INIT_JPG | IMG_INIT_PNG);

    window = SDL_CreateWindow(
        "Game - Press P to Split, H for tips",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        SCREEN_WIDTH, SCREEN_HEIGHT,
        SDL_WINDOW_SHOWN);

    renderer = SDL_CreateRenderer(window, -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

    /* Load font – try several common paths */
    font = TTF_OpenFont("arial.ttf", 25);
    if(!font) font = TTF_OpenFont(
        "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf", 25);
    if(!font) font = TTF_OpenFont(
        "/usr/share/fonts/truetype/liberation/LiberationSans-Bold.ttf", 25);

    /* Audio */
    if(Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, MIX_DEFAULT_CHANNELS, 1024) == -1)
        printf("SDL_Mixer Error: %s\n", Mix_GetError());
    else {
        music = Mix_LoadMUS("music.mp3");
        if(music) Mix_PlayMusic(music, -1);
    }

    /* Name input */
    inputPlayerName(playerName, window, renderer, font);
    startTime = SDL_GetTicks();

    Background B;
    Joueur J1, J2;

    initBackground(&B);
    initGuide(&guide, font, 1);

    /* Both players start at world centre */
    initJoueur(&J1, WORLD_WIDTH/2 - 50, WORLD_HEIGHT/2 - 30, 255, 0,   0);
    initJoueur(&J2, WORLD_WIDTH/2 + 50, WORLD_HEIGHT/2 - 30, 0,   0, 255);

    /* P1 full-screen camera centred on player */
    B.camera1.w = SCREEN_WIDTH;
    B.camera1.h = SCREEN_HEIGHT;
    B.camera1.x = J1.pos.x - SCREEN_WIDTH/2;
    B.camera1.y = J1.pos.y - SCREEN_HEIGHT/2;
    if(B.camera1.x < 0) B.camera1.x = 0;
    if(B.camera1.y < 0) B.camera1.y = 0;

    /* P2 camera */
    B.camera2.w = HALF_WIDTH;
    B.camera2.h = SCREEN_HEIGHT;
    B.camera2.x = J2.pos.x - HALF_WIDTH/2;
    B.camera2.y = J2.pos.y - SCREEN_HEIGHT/2;
    if(B.camera2.x < 0) B.camera2.x = 0;
    if(B.camera2.y < 0) B.camera2.y = 0;

    /* ---------------------------------------------------------------- */
    /* Main loop                                                          */
    /* ---------------------------------------------------------------- */
    while(continuer) {
        while(SDL_PollEvent(&event)) {
            switch(event.type) {
                case SDL_QUIT:
                    continuer = 0;
                    break;
                case SDL_KEYDOWN: {
                    SDL_Scancode sc = event.key.keysym.scancode;
                    input[sc] = 1;
                    SDL_Keycode sym = event.key.keysym.sym;
                    if(sym == SDLK_h) guide.visible = !guide.visible;
                    if(sym == SDLK_p) {
                        splitMode = !splitMode;
                        B.camera1.w = splitMode ? HALF_WIDTH : SCREEN_WIDTH;
                    }
                    break;
                }
                case SDL_KEYUP:
                    input[event.key.keysym.scancode] = 0;
                    break;
            }
        }

        /* -------------------------------------------------------------- */
        /* P1 movement (arrow keys)                                        */
        /* -------------------------------------------------------------- */
        if(input[SDL_SCANCODE_RIGHT]) {
            if(J1.pos.x < B.camera1.x+(B.camera1.w/4))
                J1.pos.x += J1.speed;
            else { scrolling(&B,0,1,NULL); J1.pos.x += J1.speed; }
        }
        if(input[SDL_SCANCODE_LEFT]) {
            if(J1.pos.x > B.camera1.x+(B.camera1.w/2))
                J1.pos.x -= J1.speed;
            else { scrolling(&B,1,1,NULL); J1.pos.x -= J1.speed; }
        }
        if(input[SDL_SCANCODE_UP]) {
            if(J1.pos.y > B.camera1.y+(B.camera1.h/2))
                J1.pos.y -= J1.speed;
            else { scrolling(&B,2,1,NULL); J1.pos.y -= J1.speed; }
        }
        if(input[SDL_SCANCODE_DOWN]) {
            if(J1.pos.y < B.camera1.y+(B.camera1.h/2))
                J1.pos.y += J1.speed;
            else { scrolling(&B,3,1,NULL); J1.pos.y += J1.speed; }
        }

        /* -------------------------------------------------------------- */
        /* P2 movement (WASD / ZQSD)                                       */
        /* -------------------------------------------------------------- */
        if(input[SDL_SCANCODE_D]) {
            if(J2.pos.x < B.camera2.x+(HALF_WIDTH/4))
                J2.pos.x += J2.speed;
            else { scrolling(&B,0,2,NULL); J2.pos.x += J2.speed; }
        }
        if(input[SDL_SCANCODE_Q] || input[SDL_SCANCODE_A]) {
            if(J2.pos.x > B.camera2.x+(HALF_WIDTH/2))
                J2.pos.x -= J2.speed;
            else { scrolling(&B,1,2,NULL); J2.pos.x -= J2.speed; }
        }
        if(input[SDL_SCANCODE_W] || input[SDL_SCANCODE_Z]) {
            if(J2.pos.y > B.camera2.y+(SCREEN_HEIGHT/2))
                J2.pos.y -= J2.speed;
            else { scrolling(&B,2,2,NULL); J2.pos.y -= J2.speed; }
        }
        if(input[SDL_SCANCODE_S]) {
            if(J2.pos.y < B.camera2.y+(SCREEN_HEIGHT/2))
                J2.pos.y += J2.speed;
            else { scrolling(&B,3,2,NULL); J2.pos.y += J2.speed; }
        }

        /* Walls + level-up check */
        checkLevelUp(&J1, &B, 1, font, &guide);
        checkLevelUp(&J2, &B, 2, font, &guide);

        /* -------------------------------------------------------------- */
        /* Render                                                           */
        /* -------------------------------------------------------------- */
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        if(splitMode == 0) {
            /* Single-screen: P1 only */
            SDL_Rect dst = {0, 0, SCREEN_WIDTH, SCREEN_HEIGHT};
            renderSurface(renderer, B.image1, &B.camera1, &dst);

            SDL_Rect p1 = {J1.pos.x - B.camera1.x,
                           J1.pos.y - B.camera1.y,
                           J1.image->w, J1.image->h};
            renderSurface(renderer, J1.image, NULL, &p1);

            if(J1.levelUp)
                drawNextLevelBanner(renderer, font, 0, SCREEN_WIDTH, J1.level);

        } else {
            /* Split-screen */
            SDL_Rect leftDst  = {0,          0, HALF_WIDTH, SCREEN_HEIGHT};
            SDL_Rect rightDst = {HALF_WIDTH,  0, HALF_WIDTH, SCREEN_HEIGHT};

            renderSurface(renderer, B.image1, &B.camera1, &leftDst);
            renderSurface(renderer, B.image2, &B.camera2, &rightDst);

            SDL_Rect p1 = {J1.pos.x - B.camera1.x,
                           J1.pos.y - B.camera1.y,
                           J1.image->w, J1.image->h};
            SDL_Rect p2 = {(J2.pos.x - B.camera2.x) + HALF_WIDTH,
                            J2.pos.y  - B.camera2.y,
                            J2.image->w, J2.image->h};
            renderSurface(renderer, J1.image, NULL, &p1);
            renderSurface(renderer, J2.image, NULL, &p2);

            if(J1.levelUp) drawNextLevelBanner(renderer,font,0,         HALF_WIDTH,J1.level);
            if(J2.levelUp) drawNextLevelBanner(renderer,font,HALF_WIDTH, HALF_WIDTH,J2.level);

            /* Divider line */
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            SDL_Rect divider = {HALF_WIDTH, 0, 2, SCREEN_HEIGHT};
            SDL_RenderFillRect(renderer, &divider);
        }

        /* -------------------------------------------------------------- */
        /* HUD                                                              */
        /* -------------------------------------------------------------- */
        currentTime = SDL_GetTicks();
        int seconds = (currentTime - startTime) / 1000;
        int minutes = seconds / 60;
        seconds = seconds % 60;
        sprintf(timeText, "Time: %02d:%02d", minutes, seconds);

        if(font) {
            /* Player name – top-left */
            renderText(renderer, font, playerName, textColor, 10, 10);

            /* Timer – top-centre */
            int tw = textWidth(font, timeText);
            renderText(renderer, font, timeText, textColor,
                       SCREEN_WIDTH/2 - tw/2, 10);

            /* Level info – top-right */
            char lvl[32];
            sprintf(lvl, "P1:Lv%d  P2:Lv%d", J1.level, J2.level);
            int lw = textWidth(font, lvl);
            renderText(renderer, font, lvl, textColor,
                       SCREEN_WIDTH - lw - 10, 10);
        }

        afficherGuide(&guide, renderer);
        SDL_RenderPresent(renderer);
        SDL_Delay(10);
    }

    /* -------------------------------------------------------------- */
    /* Cleanup                                                          */
    /* -------------------------------------------------------------- */
    int finalScore = 1000 - ((int)(currentTime - startTime) / 1000);
    if(finalScore < 0) finalScore = 0;
    saveScore(playerName, finalScore);

    SDL_FreeSurface(B.image1);
    SDL_FreeSurface(B.image2);
    SDL_FreeSurface(J1.image);
    SDL_FreeSurface(J2.image);
    if(guide.surface) SDL_FreeSurface(guide.surface);
    if(music) Mix_FreeMusic(music);
    Mix_CloseAudio();
    TTF_CloseFont(font);
    TTF_Quit();
    IMG_Quit();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
