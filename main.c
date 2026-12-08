// ---------------------------------------------------------------
//  BINARY TREE BUBBLE POP  -  a tiny raylib game to learn BSTs
//  Screens: Menu -> (Options) -> Mode -> Intro -> Name -> Choose Root -> Play -> Over
//  Modes:   1 PLAYER, or 2 PLAYERS (SPLIT SCREEN: same root, then each player gets their own
//           tree and their own random bubbles. Most points wins, or lose all hearts = you lose)
//           Player 1 = A / D      Player 2 = LEFT / RIGHT arrow keys
//  Languages: English, Filipino, Bisaya (change them in OPTION)
//  Art: pink_bubble, yellow_bubble, blue_bubble, full_heart, empty_heart, background (.png)
// ---------------------------------------------------------------
#include "raylib.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>

#define SCREEN_W      1152
#define SCREEN_H      648
#define MAX_LIVES     3
#define MAX_VALUE     999     // bubble numbers start in 1 .. MAX_VALUE and the range grows with the tree
#define NAME_MAX      12
#define BG_BUBBLES    30
#define MOVE_TIME     6.0f    // seconds you get for each LEFT / RIGHT decision
#define ROUND_TIME    60.0f   // 2 PLAYERS: length of a round in seconds (higher score wins when it ends)

// ----------------------------- languages -------------------------
typedef enum { LANG_EN, LANG_FIL, LANG_BIS, LANG_COUNT } Lang;

typedef enum {
    S_START, S_OPTION, S_EXIT,
    S_OPTIONS_TITLE, S_SOUND, S_SFX, S_MUSIC, S_VOLUME, S_LANGUAGE, S_BACK,
    S_INTRO_TITLE, S_INTRO_TEXT, S_HOWTO, S_RULES, S_SKIP,
    S_NAME_TITLE, S_NAME_SUB, S_NAME_GO,
    S_ROOT_TITLE, S_ROOT_TIP,
    S_SCORE, S_PLACED, S_COMPARE, S_LEFT, S_RIGHT, S_NEWBUBBLE,
    S_GOOD, S_WRONG, S_BIGGER, S_SMALLER, S_TIMEUP,
    S_WIN, S_LOSE, S_WIN_MSG, S_LOSE_MSG, S_FINAL, S_AGAIN, S_MENU,
    S_BOARD, S_BOARD_TITLE, S_BOARD_EMPTY, S_NEWBEST, S_COL_RANK, S_COL_NAME, S_COL_SCORE,
    S_VIEWHINT, S_HEART_BONUS,
    S_MODE_TITLE, S_ONE_PLAYER, S_TWO_PLAYERS, S_TWO_RULE, S_PLAYER_N, S_NEXT,
    S_TURN, S_PLAYER_WINS, S_OUT_HEARTS, S_DRAW, S_TIME_OVER, S_VIEWKEY,
    S_COUNT
} StrId;

//                              English                Filipino                    Bisaya
static const char *TEXT[S_COUNT][LANG_COUNT] = {
    [S_START]         = { "START",                "SIMULAN",                  "SUGDI" },
    [S_OPTION]        = { "OPTION",               "OPSYON",                   "OPSYON" },
    [S_EXIT]          = { "EXIT",                 "LUMABAS",                  "GAWAS" },

    [S_OPTIONS_TITLE] = { "OPTIONS",              "MGA OPSYON",               "MGA OPSYON" },
    [S_SOUND]         = { "SOUND",                "TUNOG",                    "TUNOG" },
    [S_SFX]           = { "Sound effects:",       "Mga tunog:",               "Mga tunog:" },
    [S_MUSIC]         = { "Music:",               "Musika:",                  "Musika:" },
    [S_VOLUME]        = { "Volume:",              "Lakas:",                   "Kusog:" },
    [S_LANGUAGE]      = { "LANGUAGE",             "WIKA",                     "PINULONGAN" },
    [S_BACK]          = { "BACK",                 "BALIK",                    "BALIK" },

    [S_INTRO_TITLE]   = { "GAME INTRODUCTION",    "PANIMULA NG LARO",         "PAGPAKILA SA DULA" },
    [S_INTRO_TEXT]    = { "THIS GAME IS ABOUT\nLEARNING BINARY TREE\nIN A FUN WAY",
                          "ANG LARONG ITO AY TUNGKOL\nSA PAG-AARAL NG BINARY TREE\nSA MASAYANG PARAAN",
                          "KINI NGA DULA KAY BAHIN SA\nPAGTUON SA BINARY TREE\nSA MALIPAYON NGA PAAGI" },
    [S_HOWTO]         = { "How to play:",         "Paano maglaro:",           "Unsaon pagdula:" },
    [S_RULES]         = {
        "- Every new bubble has to find its place in the tree.\n"
        "- Compare it with the node you are at:\n"
        "      smaller number  ->  go LEFT\n"
        "      bigger number   ->  go RIGHT\n"
        "- Reach an empty spot and the bubble POPS into the tree!\n"
        "- Wrong move = lose a heart. Every 10 bubbles = +1 heart. No end: grow it huge!",

        "- Bawat bagong bubble ay hahanap ng tamang lugar sa tree.\n"
        "- Ikumpara ito sa node na kinaroroonan mo:\n"
        "      mas maliit na numero  ->  pumunta sa KALIWA\n"
        "      mas malaking numero   ->  pumunta sa KANAN\n"
        "- Kapag nasa bakanteng lugar na, POP! papasok ang bubble!\n"
        "- Maling galaw = mawawalan ng puso. Bawat 10 bubble = +1 puso. Walang katapusan!",

        "- Ang matag bag-ong bubble mangita og saktong lugar sa tree.\n"
        "- Itandi kini sa node nga imong gibarogan:\n"
        "      mas gamay nga numero  ->  paingon sa WALA\n"
        "      mas dako nga numero   ->  paingon sa TUO\n"
        "- Kung naa na sa walay sulod nga lugar, POP! mosulod ang bubble!\n"
        "- Sayop = mawad-an og kasingkasing. Matag 10 ka bubble = +1. Walay katapusan!" },
    [S_SKIP]          = { "SKIP ->",              "LAKTAWAN ->",              "LAKTAW ->" },

    [S_NAME_TITLE]    = { "ENTER YOUR NAME",      "ILAGAY ANG IYONG PANGALAN", "ISULAT ANG IMONG NGALAN" },
    [S_NAME_SUB]      = { "This is the name you will play with.",
                          "Ito ang pangalang gagamitin mo sa laro.",
                          "Kini ang ngalan nga imong gamiton sa dula." },
    [S_NAME_GO]       = { "START ->",             "SIMULAN ->",               "SUGDI ->" },

    [S_ROOT_TITLE]    = { "CHOOSE YOUR ROOT NODE", "PUMILI NG IYONG ROOT NODE", "PILI-A ANG IMONG ROOT NODE" },
    [S_ROOT_TIP]      = { "The root is where every new bubble starts its journey.  (click a bubble or press 1 / 2 / 3)",
                          "Dito nagsisimula ang bawat bagong bubble.  (i-click ang bubble o pindutin ang 1 / 2 / 3)",
                          "Dinhi magsugod ang matag bag-ong bubble.  (i-click ang bubble o pislita ang 1 / 2 / 3)" },

    [S_SCORE]         = { "score: %d",            "puntos: %d",               "puntos: %d" },
    [S_PLACED]        = { "Bubbles Placed: %d", "Mga bubble na nailagay: %d", "Mga bubble nga nabutang: %d" },
    [S_COMPARE]       = { "Compare %d with %d",   "Ikumpara ang %d sa %d",    "Itandi ang %d sa %d" },
    [S_LEFT]          = { "LEFT",                 "KALIWA",                   "WALA" },
    [S_RIGHT]         = { "RIGHT",                "KANAN",                    "TUO" },
    [S_NEWBUBBLE]     = { "NEW BUBBLE (NODE)",    "BAGONG BUBBLE (NODE)",     "BAG-ONG BUBBLE (NODE)" },

    [S_GOOD]          = { "Good! Keep going...",  "Tama! Tuloy lang...",      "Sakto! Padayon..." },
    // order of the arguments: new value, bigger/smaller, node value, direction
    [S_WRONG]         = { "Wrong!\n%d is %s than %d,\nso it goes %s.",
                          "Mali!\n%d ay %s sa %d,\nkaya pumunta sa %s.",
                          "Sayop!\n%d mas %s sa %d,\nbusa paingon sa %s." },
    [S_BIGGER]        = { "bigger",               "mas malaki",               "dako" },
    [S_SMALLER]       = { "smaller",              "mas maliit",               "gamay" },
    [S_TIMEUP]        = { "Time's up!\nTry to be faster.",
                          "Naubos ang oras!\nBilisan mo pa.",
                          "Wala nay oras!\nPagdali pa." },

    [S_WIN]           = { "YOU WIN!",             "PANALO KA!",               "NIDAOG KA!" },
    [S_LOSE]          = { "GAME OVER",            "TAPOS NA ANG LARO",        "TAPOS NA ANG DULA" },
    [S_WIN_MSG]       = { "You placed every bubble in the right spot!",
                          "Nailagay mo lahat ng bubble sa tamang lugar!",
                          "Nabutang nimo tanan nga bubble sa saktong lugar!" },
    [S_LOSE_MSG]      = { "Remember: smaller goes LEFT, bigger goes RIGHT.",
                          "Tandaan: mas maliit sa KALIWA, mas malaki sa KANAN.",
                          "Hinumdomi: mas gamay sa WALA, mas dako sa TUO." },
    [S_FINAL]         = { "%s  -  score: %d",     "%s  -  puntos: %d",        "%s  -  puntos: %d" },
    [S_AGAIN]         = { "PLAY AGAIN",           "LARO ULIT",                "DULA PAG-USAB" },
    [S_MENU]          = { "MENU",                 "MENU",                     "MENU" },

    [S_BOARD]         = { "LEADERBOARD",          "RANKING",                  "RANKING" },
    [S_BOARD_TITLE]   = { "LEADERBOARD",          "TALAAN NG MGA PANGUNA",    "LISTAHAN SA MGA UNA" },
    [S_BOARD_EMPTY]   = { "No scores yet. Be the first!",
                          "Wala pang puntos. Ikaw ang una!",
                          "Wala pay puntos. Ikaw ang una!" },
    [S_NEWBEST]       = { "NEW HIGH SCORE!  Rank #%d",
                          "BAGONG MATAAS NA PUNTOS!  Ranggo #%d",
                          "BAG-ONG TAAS NGA PUNTOS!  Ranggo #%d" },
    [S_COL_RANK]      = { "RANK",                 "RANGGO",                   "RANGGO" },
    [S_COL_NAME]      = { "NAME",                 "PANGALAN",                 "NGALAN" },
    [S_COL_SCORE]     = { "SCORE",                "PUNTOS",                   "PUNTOS" },
    [S_VIEWHINT]      = { "TAB: see whole tree   mouse wheel: zoom",
                          "TAB: tingnan ang buong tree   mouse wheel: zoom",
                          "TAB: tan-awa ang tibuok tree   mouse wheel: zoom" },
    [S_HEART_BONUS]   = { "POP! +10  +1 heart!",  "POP! +10  +1 puso!",       "POP! +10  +1 kasingkasing!" },

    // ---- 2 player mode (split screen) ----
    [S_MODE_TITLE]    = { "CHOOSE GAME MODE",     "PUMILI NG MODE NG LARO",   "PILI-A ANG MODE SA DULA" },
    [S_ONE_PLAYER]    = { "1 PLAYER",             "1 MANLALARO",              "1 KA MANDURULA" },
    [S_TWO_PLAYERS]   = { "2 PLAYERS",            "2 MANLALARO",              "2 KA MANDURULA" },
    [S_TWO_RULE]      = { "Split screen! Same root. Most points wins; lose all hearts and you lose.",
                          "Hati ang screen! Parehong root. Mas mataas na puntos ang panalo; ubos ang puso, talo.",
                          "Gibahin ang screen! Parehas ang root. Taas nga puntos modaog; mahurot ang kasingkasing, napildi." },
    [S_PLAYER_N]      = { "PLAYER %d",            "MANLALARO %d",             "MANDURULA %d" },
    [S_NEXT]          = { "NEXT ->",              "SUSUNOD ->",               "SUNOD ->" },
    [S_TURN]          = { "Turn: %s",             "Turno ni %s",              "Turno ni %s" },
    [S_PLAYER_WINS]   = { "%s WINS!",             "PANALO SI %s!",            "NIDAOG SI %s!" },
    [S_OUT_HEARTS]    = { "%s ran out of hearts!",
                          "Naubusan ng puso si %s!",
                          "Nawad-an og kasingkasing si %s!" },
    [S_DRAW]          = { "IT'S A DRAW!",         "TABLA!",                   "TABLA!" },
    [S_TIME_OVER]     = { "Time is up! The higher score wins.",
                          "Tapos na ang oras! Panalo ang mas mataas na puntos.",
                          "Tapos na ang oras! Modaog ang mas taas nga puntos." },
    [S_VIEWKEY]       = { "%s: see whole tree",   "%s: tingnan ang buong tree", "%s: tan-awa ang tibuok tree" },
};

static int lang = LANG_EN;
#define T(id) TEXT[id][lang]

// ----------------------------- types -----------------------------
typedef enum { SCR_MENU, SCR_MODE, SCR_OPTIONS, SCR_INTRO, SCR_NAME, SCR_ROOT, SCR_PLAY, SCR_OVER, SCR_BOARD } Screen;

typedef struct {
    int value;
    int left, right;      // indices into nodes[], -1 = empty
    int order, depth;     // used for layout
    Vector2 pos;
    double born;          // time the node was popped in (for animation)
} Node;

typedef struct { Vector2 pos; float radius, speed, phase; } BgBubble;

// ----------------------------- game state ------------------------
// Everything that belongs to ONE player's tree / screen half lives in a PState.
// 1 player mode uses ps[0] only. 2 player mode uses ps[0] (left half) and ps[1] (right half).
// "P" points at the player that is being updated / drawn right now, and the short names below
// (nodes, cur, newValue ...) are just shortcuts to P's data, so the tree code works for either player.
typedef struct {
    Node *nodes;                    // grows as needed: the tree has no size limit
    int nodeCap, nodeCount;
    int cur;                        // node the new bubble is being compared with
    int newValue;                   // value of the bubble to place
    float treeW, treeH;             // size of the whole tree (world units)
    Camera2D camera;
    bool overview;                  // zoom out to see the whole tree
    float userZoom;                 // mouse wheel zoom
    char message[128];
    float messageTimer;
    Color messageColor;
    float shakeTimer;
    float moveTimer;                // seconds left for the current decision
    Rectangle area;                 // this player's tree panel on the screen
} PState;

static PState ps[2];
static PState *P = &ps[0];

#define nodes         (P->nodes)
#define nodeCap       (P->nodeCap)
#define nodeCount     (P->nodeCount)
#define cur           (P->cur)
#define newValue      (P->newValue)
#define treeW         (P->treeW)
#define treeH         (P->treeH)
#define camera        (P->camera)
#define overview      (P->overview)
#define userZoom      (P->userZoom)
#define message       (P->message)
#define messageTimer  (P->messageTimer)
#define messageColor  (P->messageColor)
#define shakeTimer    (P->shakeTimer)
#define moveTimer     (P->moveTimer)
#define TREE_AREA     (P->area)

static bool won = false;            // 1P: won the round / 2P: round ended by time (not by hearts)
static int rootChoices[3];
static float roundTimer = ROUND_TIME;   // 2 player mode: seconds left in the round

// ---- players ----
// numPlayers = 1 or 2.  In 2 player mode the screen is split: both players start with the SAME
// root, then each one plays on their own tree with their own random bubbles, at the same time.
//   player 1 (index 0) uses A / D,  player 2 (index 1) uses the LEFT / RIGHT arrow keys.
// Every player has their own hearts, score and bubble count.
// Round ends when someone loses all hearts (they lose) or the round timer runs out (higher score wins).
static int numPlayers = 1;
static int turn = 0;                // index of the player being processed (P = &ps[turn]); always 0 in 1 player mode
static int lives[2]  = { MAX_LIVES, MAX_LIVES };
static int score[2]  = { 0, 0 };
static int placed[2] = { 0, 0 };    // bubbles each player popped into the tree
static int winnerIdx = -1;          // 2 player mode: who won the round (-1 = draw)
static int nameStep = 0;            // name screen: 0 = typing player 1's name, 1 = player 2's
static char playerName[NAME_MAX + 1]  = "";
static char playerName2[NAME_MAX + 1] = "";

static bool sfxOn = true;           // sound effect settings (OPTION screen)
static float sfxVolume = 0.8f;
static bool musicOn = true;         // background music settings (OPTION screen)
static float musicVolume = 0.6f;
static Screen screen = SCR_MENU;
static bool wantsExit = false;

static BgBubble bg[BG_BUBBLES];

static const Color P1_COLOR = { 102, 191, 255, 255 };   // SKYBLUE
static const Color P2_COLOR = { 255, 161, 193, 255 };   // pink

static const char *NameOf(int p) { return p == 0 ? playerName : playerName2; }

// ----------------------------- art -------------------------------
// Your own pictures (PNG). The game looks for them in an "assets" folder first,
// then next to the game. If a picture is missing, the built-in drawing is used instead.
typedef enum { BUB_BLUE, BUB_YELLOW, BUB_PINK } BubbleStyle;

static Texture2D texBubble[3];      // blue_bubble.png, yellow_bubble.png, pink_bubble.png
static Texture2D texHeartFull;      // full_heart.png
static Texture2D texHeartEmpty;     // empty_heart.png
static Texture2D texBackground;     // background.png (used on every screen of the game)

static Texture2D LoadArt(const char *name)
{
    const char *dirs[] = { "assets/", "", "../assets/" };
    const char *exts[] = { ".png", ".jpg" };                // tries .png first, then .jpg
    for (int i = 0; i < 3; i++) {
        for (int e = 0; e < 2; e++) {
            const char *path = TextFormat("%s%s%s", dirs[i], name, exts[e]);
            if (!FileExists(path)) continue;
            Texture2D t = LoadTexture(path);
            if (t.id > 0) {
                GenTextureMipmaps(&t);                      // smooth when the picture is drawn smaller
                SetTextureFilter(t, TEXTURE_FILTER_TRILINEAR);
                TraceLog(LOG_INFO, "ART: loaded %s (%dx%d)", path, t.width, t.height);
                return t;
            }
            TraceLog(LOG_WARNING, "ART: %s exists but could not be loaded", path);
        }
    }
    TraceLog(LOG_WARNING, "ART: %s (.png or .jpg) not found (using the built-in drawing)", name);
    return (Texture2D){ 0 };
}

// Draws a texture centred on c, scaled so its longest side is 'box' pixels (keeps the proportions).
static void DrawTextureFit(Texture2D tex, Vector2 c, float box, Color tint)
{
    float m = (float)(tex.width > tex.height ? tex.width : tex.height);
    float w = tex.width * box / m;
    float h = tex.height * box / m;
    DrawTexturePro(tex, (Rectangle){ 0, 0, (float)tex.width, (float)tex.height },
                   (Rectangle){ c.x, c.y, w, h }, (Vector2){ w / 2.0f, h / 2.0f }, 0.0f, tint);
}

// ----------------------------- sound -----------------------------
static Sound sndBloop;   // a bubble pops into the tree
static Sound sndPop;     // wrong move

static Music bgmMenu;    // mainsong (menu screens)
static Music bgmGame;    // maingame (after you press START)
static Music *currentMusic = NULL;

// SFX settings only change the sound effects, music settings only change the music.
static void ApplyVolumes(void)
{
    float sv = sfxOn ? sfxVolume : 0.0f;
    float mv = musicOn ? musicVolume : 0.0f;
    SetSoundVolume(sndBloop, sv);
    SetSoundVolume(sndPop, sv);
    SetMusicVolume(bgmMenu, mv);
    SetMusicVolume(bgmGame, mv);
}

// Builds a short sound in code, so no audio files are needed.
// The pitch glides from f0 to f1 (Hz); 'noise' (0..1) mixes in a crackly pop;
// a bigger 'decay' makes the sound fade out faster.
static Sound MakeSound(float f0, float f1, float seconds, float volume, float noise, float decay)
{
    const int rate = 44100;
    int frames = (int)(rate * seconds);
    short *samples = (short *)MemAlloc(frames * sizeof(short));
    float phase = 0.0f;
    for (int i = 0; i < frames; i++) {
        float t = (float)i / (float)frames;
        phase += 2.0f * PI * (f0 + (f1 - f0) * t) / (float)rate;
        float env = expf(-decay * t) * (t < 0.02f ? t / 0.02f : 1.0f);   // tiny fade-in avoids clicks
        float n = (float)GetRandomValue(-1000, 1000) / 1000.0f;
        float s = (sinf(phase) * (1.0f - noise) + n * noise) * env * volume;
        samples[i] = (short)(s * 32000.0f);
    }
    Wave w = { 0 };
    w.frameCount = (unsigned int)frames;
    w.sampleRate = rate;
    w.sampleSize = 16;
    w.channels = 1;
    w.data = samples;
    Sound snd = LoadSoundFromWave(w);
    UnloadWave(w);
    return snd;
}

// Menu music on the menu / options / leaderboard screens, game music everywhere else.
static void UpdateBackgroundMusic(void)
{
    static Screen prevScreen = SCR_MENU;
    static bool gameMusic = false;
    if (screen != prevScreen) {
        if (screen == SCR_MENU || screen == SCR_OPTIONS) gameMusic = false;
        else if (screen == SCR_BOARD) gameMusic = (prevScreen == SCR_OVER);   // leaderboard after a round keeps the game song
        else gameMusic = true;                                                // mode, intro, name, root, play, game over
        prevScreen = screen;
    }
    Music *want = gameMusic ? &bgmGame : &bgmMenu;
    if (want != currentMusic) {
        if (currentMusic) StopMusicStream(*currentMusic);
        currentMusic = want;
        PlayMusicStream(*currentMusic);                 // starts from the beginning
    }
    UpdateMusicStream(*currentMusic);
}

// Loads "<base>.ogg", "<base>.mp3" or "<base>.wav" (first one that really loads) and logs what happened.
static Music LoadBgm(const char *base, char *usedName, int n)
{
    const char *exts[] = { ".ogg", ".mp3", ".wav" };
    Music m = { 0 };
    for (int i = 0; i < 3; i++) {
        const char *path = TextFormat("%s%s", base, exts[i]);
        if (!FileExists(path)) continue;
        m = LoadMusicStream(path);
        if (m.frameCount > 0) {
            snprintf(usedName, n, "%s", path);
            TraceLog(LOG_INFO, "BGM: using %s", path);
            return m;
        }
        TraceLog(LOG_WARNING, "BGM: %s exists but could not be decoded", path);
    }
    snprintf(usedName, n, "(none)");
    TraceLog(LOG_WARNING, "BGM: no playable file found for %s", base);
    return m;
}

// ----------------------------- helpers ---------------------------
static void DrawTextCentered(const char *t, int cx, int y, int size, Color c)
{
    DrawText(t, cx - MeasureText(t, size) / 2, y, size, c);
}

// Draws a numbered bubble using your art (blue / yellow / pink). 'alpha' fades it (1 = solid).
static void DrawBubble(Vector2 c, float r, int value, BubbleStyle style, float alpha)
{
    Texture2D tex = texBubble[style];
    if (tex.id > 0) {
        DrawTextureFit(tex, c, r * 2.0f, Fade(WHITE, alpha));
    } else {                                                // no picture found: built-in look
        Color col = style == BUB_YELLOW ? GOLD : (style == BUB_PINK ? PINK : SKYBLUE);
        DrawCircleV(c, r, Fade((Color){ 15, 25, 60, 255 }, alpha));
        DrawCircleV(c, r, Fade(col, 0.35f * alpha));
        DrawRing(c, r - 3, r, 0, 360, 48, Fade(col, alpha));
        DrawCircleV((Vector2){ c.x - r * 0.4f, c.y - r * 0.4f }, r * 0.14f, Fade(WHITE, 0.75f * alpha));
    }

    char buf[8];
    snprintf(buf, sizeof buf, "%d", value);
    int size = (int)(r * 0.9f);
    if (size < 1) size = 1;
    int w = MeasureText(buf, size);
    if (w > r * 1.7f) {                                     // long numbers (3 digits) shrink to fit
        size = (int)(size * (r * 1.7f) / w);
        if (size < 1) size = 1;
        w = MeasureText(buf, size);
    }
    int tx = (int)(c.x - w / 2), ty = (int)(c.y - size / 2);
    DrawText(buf, tx + 1, ty + 1, size, Fade(BLACK, 0.55f * alpha));   // little shadow so the number is easy to read
    DrawText(buf, tx, ty, size, Fade(WHITE, alpha));
}

static bool Button(Rectangle r, const char *text)
{
    bool hover = CheckCollisionPointRec(GetMousePosition(), r);
    DrawRectangleRounded(r, 0.4f, 12, hover ? SKYBLUE : Fade(SKYBLUE, 0.45f));
    DrawRectangleLinesEx(r, 2, WHITE);
    int size = 28;
    DrawText(text, (int)(r.x + r.width / 2 - MeasureText(text, size) / 2),
             (int)(r.y + r.height / 2 - size / 2), size, hover ? DARKBLUE : WHITE);
    return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

static bool ArrowButton(Rectangle r, bool right)
{
    bool hover = CheckCollisionPointRec(GetMousePosition(), r);
    DrawRectangleRounded(r, 0.3f, 10, hover ? Fade(GOLD, 0.9f) : Fade(WHITE, 0.2f));
    DrawRectangleLinesEx(r, 2, WHITE);
    float cx = r.x + r.width / 2, cy = r.y + r.height / 2;
    Color c = hover ? DARKBLUE : WHITE;
    if (right) {
        DrawRectangle((int)(cx - 24), (int)(cy - 5), 28, 10, c);
        DrawTriangle((Vector2){ cx + 26, cy }, (Vector2){ cx + 4, cy - 18 }, (Vector2){ cx + 4, cy + 18 }, c);
    } else {
        DrawRectangle((int)(cx - 4), (int)(cy - 5), 28, 10, c);
        DrawTriangle((Vector2){ cx - 26, cy }, (Vector2){ cx - 4, cy + 18 }, (Vector2){ cx - 4, cy - 18 }, c);
    }
    return hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

// Built-in heart, only used when full_heart.png / empty_heart.png are missing.
static void DrawHeart(float x, float y, float s, Color c)
{
    DrawCircleV((Vector2){ x - s * 0.25f, y }, s * 0.28f, c);
    DrawCircleV((Vector2){ x + s * 0.25f, y }, s * 0.28f, c);
    DrawTriangle((Vector2){ x - s * 0.52f, y + s * 0.08f },
                 (Vector2){ x, y + s * 0.62f },
                 (Vector2){ x + s * 0.52f, y + s * 0.08f }, c);
}

// A life: your full_heart / empty_heart art, centred on (x, y).
static void DrawHeartIcon(float x, float y, float size, bool full)
{
    Texture2D tex = full ? texHeartFull : texHeartEmpty;
    if (tex.id > 0) DrawTextureFit(tex, (Vector2){ x, y }, size, WHITE);
    else DrawHeart(x, y - 6.0f, size * 0.85f, full ? (Color){ 255, 80, 100, 255 } : Fade(WHITE, 0.2f));
}

// ----------------------------- background ------------------------
static void InitBackground(void)
{
    for (int i = 0; i < BG_BUBBLES; i++) {
        bg[i].pos = (Vector2){ (float)GetRandomValue(0, SCREEN_W), (float)GetRandomValue(0, SCREEN_H) };
        bg[i].radius = (float)GetRandomValue(6, 26);
        bg[i].speed = (float)GetRandomValue(15, 45);
        bg[i].phase = (float)GetRandomValue(0, 628) / 100.0f;
    }
}

// Called at the start of every frame, so the background shows on EVERY screen.
static void DrawBackground(void)
{
    if (texBackground.id > 0) {
        // Scale the picture to COVER the whole window (keeps proportions, crops the extra)
        float sx = (float)SCREEN_W / texBackground.width;
        float sy = (float)SCREEN_H / texBackground.height;
        float s  = sx > sy ? sx : sy;
        float w  = texBackground.width * s;
        float h  = texBackground.height * s;
        DrawTexturePro(texBackground,
                       (Rectangle){ 0, 0, (float)texBackground.width, (float)texBackground.height },
                       (Rectangle){ (SCREEN_W - w) / 2.0f, (SCREEN_H - h) / 2.0f, w, h },
                       (Vector2){ 0, 0 }, 0.0f, WHITE);
        return;                                  // image found: skip the built-in gradient + floating rings
    }

    // ---- no background.png found: the original look ----
    float dt = GetFrameTime();
    DrawRectangleGradientV(0, 0, SCREEN_W, SCREEN_H, (Color){ 12, 20, 48, 255 }, (Color){ 34, 60, 120, 255 });
    for (int i = 0; i < BG_BUBBLES; i++) {
        bg[i].pos.y -= bg[i].speed * dt;
        if (bg[i].pos.y < -bg[i].radius) {
            bg[i].pos.y = SCREEN_H + bg[i].radius;
            bg[i].pos.x = (float)GetRandomValue(0, SCREEN_W);
        }
        Vector2 p = { bg[i].pos.x + sinf((float)GetTime() + bg[i].phase) * 10.0f, bg[i].pos.y };
        DrawRing(p, bg[i].radius - 1.5f, bg[i].radius, 0, 360, 24, Fade(WHITE, 0.22f));
    }
}

// ----------------------------- tree logic ------------------------
// All of these work on the player P points at.

// Makes sure nodes[] has room for 'needed' nodes (doubles the memory when it runs out).
static void EnsureNodes(int needed)
{
    if (needed <= nodeCap) return;
    int newCap = nodeCap ? nodeCap * 2 : 256;
    while (newCap < needed) newCap *= 2;
    Node *p = (Node *)realloc(nodes, (size_t)newCap * sizeof(Node));
    if (!p) return;                                         // out of memory: keep what we have
    nodes = p;
    nodeCap = newCap;
}

static bool InTree(int v)
{
    for (int i = 0; i < nodeCount; i++) if (nodes[i].value == v) return true;
    return false;
}

static int NewUniqueValue(void)
{
    int v;
    int range = MAX_VALUE + nodeCount * 20;                 // more bubbles -> bigger numbers, so they stay unique
    if (range > 30000) range = 30000;
    int tries = 0;
    do { v = GetRandomValue(1, range); } while (InTree(v) && ++tries < 1000);
    return v;
}

static void Walk(int i, int depth, int *counter, int *maxDepth)
{
    if (i < 0) return;
    Walk(nodes[i].left, depth + 1, counter, maxDepth);
    nodes[i].order = (*counter)++;
    nodes[i].depth = depth;
    if (depth > *maxDepth) *maxDepth = depth;
    Walk(nodes[i].right, depth + 1, counter, maxDepth);
}

// The tree lives in "world" coordinates and a camera looks at it, so it can grow forever.
#define SPACING_X  62.0f      // world distance between neighbouring nodes
#define SPACING_Y  84.0f      // world distance between tree levels

static void LayoutTree(void)
{
    if (nodeCount == 0) return;
    int counter = 0, maxDepth = 0;
    Walk(0, 0, &counter, &maxDepth);
    for (int i = 0; i < nodeCount; i++) {
        nodes[i].pos.x = nodes[i].order * SPACING_X;
        nodes[i].pos.y = nodes[i].depth * SPACING_Y;
    }
    treeW = (nodeCount - 1) * SPACING_X;
    treeH = maxDepth * SPACING_Y;
}

// The camera follows the node the new bubble is being compared with (or shows the whole tree).
// (Named UpdateTreeCamera because raylib already has its own UpdateCamera.)
static void UpdateTreeCamera(float dt, bool snap)
{
    Vector2 want;
    float zoom;
    if (overview) {
        want = (Vector2){ treeW / 2.0f, treeH / 2.0f };
        float zx = (TREE_AREA.width - 80.0f) / (treeW + 60.0f);
        float zy = (TREE_AREA.height - 80.0f) / (treeH + 60.0f);
        zoom = zx < zy ? zx : zy;
        if (zoom > 1.0f) zoom = 1.0f;
    } else {
        want = nodes[cur].pos;
        zoom = userZoom;
    }
    float k = snap ? 1.0f : 1.0f - expf(-8.0f * dt);
    camera.offset = (Vector2){ TREE_AREA.x + TREE_AREA.width / 2.0f, TREE_AREA.y + TREE_AREA.height / 2.0f };
    camera.target.x += (want.x - camera.target.x) * k;
    camera.target.y += (want.y - camera.target.y) * k;
    camera.zoom += (zoom - camera.zoom) * k;
    camera.rotation = 0.0f;
}

// Call this between BeginMode2D(camera) and EndMode2D().
static void DrawTree(bool playing)
{
    float lw = 3.0f / (camera.zoom > 0.1f ? camera.zoom : 0.1f);   // keep lines visible when zoomed out
    if (lw < 3.0f) lw = 3.0f;
    for (int i = 0; i < nodeCount; i++) {
        if (nodes[i].left  >= 0) DrawLineEx(nodes[i].pos, nodes[nodes[i].left].pos,  lw, Fade(WHITE, 0.6f));
        if (nodes[i].right >= 0) DrawLineEx(nodes[i].pos, nodes[nodes[i].right].pos, lw, Fade(WHITE, 0.6f));
    }
    for (int i = 0; i < nodeCount; i++) {
        Vector2 sp = GetWorldToScreen2D(nodes[i].pos, camera);
        if (sp.x < TREE_AREA.x - 80 || sp.x > TREE_AREA.x + TREE_AREA.width + 80 ||
            sp.y < TREE_AREA.y - 80 || sp.y > TREE_AREA.y + TREE_AREA.height + 80) continue;   // off-screen
        float age = (float)(GetTime() - nodes[i].born);
        float r = 24.0f;
        if (age < 0.5f) {                                   // "pop" animation
            float t = age / 0.5f;
            r = 24.0f * (0.4f + 0.6f * t * (2.0f - t));
            DrawRing(nodes[i].pos, r + t * 30.0f, r + t * 30.0f + 3.0f, 0, 360, 36, Fade(WHITE, 1.0f - t));
        }
        bool active = playing && i == cur;
        DrawBubble(nodes[i].pos, r, nodes[i].value, active ? BUB_YELLOW : BUB_BLUE, 1.0f);
        if (i == 0) DrawText("root node", (int)nodes[i].pos.x + 32, (int)nodes[i].pos.y - 8, 18, Fade(WHITE, 0.6f));
        if (active) {
            float pulse = sinf((float)GetTime() * 6.0f) * 2.0f;
            DrawRing(nodes[i].pos, r + 6 + pulse, r + 9 + pulse, 0, 360, 36, Fade(GOLD, 0.8f));
            // small ghost of the new bubble next to the node being compared
            DrawBubble((Vector2){ nodes[i].pos.x + 40, nodes[i].pos.y - 32 }, 15, newValue, BUB_PINK, 0.9f);
        }
    }
}

static void RollRootChoices(void)
{
    for (int i = 0; i < 3; i++) {
        int v, ok;
        do {
            v = GetRandomValue(1, MAX_VALUE);
            ok = 1;
            for (int j = 0; j < i; j++) if (rootChoices[j] == v) ok = 0;
        } while (!ok);
        rootChoices[i] = v;
    }
}

// ----------------------------- leaderboard -----------------------
// Top scores are saved in leaderboard.txt (in the folder you run the game from).
// Only 1 PLAYER rounds are saved to the leaderboard.
#define BOARD_SIZE  10
#define BOARD_FILE  "leaderboard.txt"

typedef struct { char name[NAME_MAX + 1]; int score; } Entry;
static Entry board[BOARD_SIZE];
static int boardCount = 0;
static int lastRank = -1;           // position of the score just earned (-1 = not on the board)

static void SaveBoard(void)
{
    FILE *f = fopen(BOARD_FILE, "w");
    if (!f) return;
    for (int i = 0; i < boardCount; i++) fprintf(f, "%d %s\n", board[i].score, board[i].name);
    fclose(f);
}

static void LoadBoard(void)
{
    boardCount = 0;
    FILE *f = fopen(BOARD_FILE, "r");
    if (!f) return;
    while (boardCount < BOARD_SIZE &&
           fscanf(f, "%d %12[^\n]", &board[boardCount].score, board[boardCount].name) == 2)
        boardCount++;
    fclose(f);
}

// Same name = same player (capital letters don't matter).
static bool SameName(const char *a, const char *b)
{
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) return false;
        a++; b++;
    }
    return *a == *b;
}

static void AddScore(const char *name, int pts)
{
    lastRank = -1;
    if (pts <= 0) return;

    // Same name = same player: keep only their best score.
    for (int i = 0; i < boardCount; i++) {
        if (SameName(board[i].name, name)) {
            if (pts <= board[i].score) return;              // not a new personal best
            for (int j = i; j < boardCount - 1; j++) board[j] = board[j + 1];
            boardCount--;                                   // remove the old entry, then re-insert below
            break;
        }
    }

    int pos = 0;
    while (pos < boardCount && board[pos].score >= pts) pos++;      // ties go below older scores
    if (pos >= BOARD_SIZE) return;                                  // not good enough for the top 10
    int last = boardCount < BOARD_SIZE ? boardCount : BOARD_SIZE - 1;
    for (int i = last; i > pos; i--) board[i] = board[i - 1];
    snprintf(board[pos].name, sizeof board[pos].name, "%s", name);
    board[pos].score = pts;
    if (boardCount < BOARD_SIZE) boardCount++;
    lastRank = pos;
    SaveBoard();
}

// Round finished: record the score and show the result screen.
//   1 player : win = true only if the PC ran out of memory (the tree has no size limit)
//   2 players: win = true -> the round ended by TIME (or memory): higher score wins, equal = draw
//              win = false -> somebody ran out of hearts: that player loses
static void EndRound(bool win)
{
    won = win;
    if (numPlayers == 1) {
        AddScore(playerName, score[0]);
    } else {
        lastRank = -1;
        if (lives[0] <= 0 && lives[1] > 0)      winnerIdx = 1;
        else if (lives[1] <= 0 && lives[0] > 0) winnerIdx = 0;
        else if (score[0] > score[1])           winnerIdx = 0;
        else if (score[1] > score[0])           winnerIdx = 1;
        else                                    winnerIdx = -1;     // draw
    }
    screen = SCR_OVER;
}

// Sets up player p's tree: it starts with just the root node. In 2 player mode p also gets half of the screen.
static void InitTree(int p, int rootValue)
{
    P = &ps[p];
    turn = p;
    EnsureNodes(2);
    nodeCount = 1;
    nodes[0] = (Node){ rootValue, -1, -1, 0, 0, { 0, 0 }, GetTime() };
    cur = 0;
    message[0] = '\0';
    messageTimer = 0.0f;
    shakeTimer = 0.0f;
    newValue = NewUniqueValue();                            // every player rolls their OWN random bubbles
    moveTimer = MOVE_TIME;
    overview = false;
    userZoom = 1.0f;
    if (numPlayers == 1)      TREE_AREA = (Rectangle){ 40, 110, 760, 500 };
    else if (p == 0)          TREE_AREA = (Rectangle){ 20, 110, 552, 420 };     // left half
    else                      TREE_AREA = (Rectangle){ 580, 110, 552, 420 };    // right half
    LayoutTree();
    UpdateTreeCamera(0.0f, true);                           // start looking at the root
}

static void StartRound(int rootValue)
{
    for (int p = 0; p < 2; p++) { lives[p] = MAX_LIVES; score[p] = 0; placed[p] = 0; }
    winnerIdx = -1;
    won = false;
    lastRank = -1;
    roundTimer = ROUND_TIME;
    for (int p = 0; p < numPlayers; p++) InitTree(p, rootValue);   // both players get the SAME root
    P = &ps[0];
    turn = 0;
    screen = SCR_PLAY;
}

// Next bubble: back to the root with a fresh random number (for the player P points at).
static void NextTurn(void)
{
    cur = 0;
    newValue = NewUniqueValue();
    moveTimer = MOVE_TIME;
}

static void MakeMove(bool goRight)
{
    EnsureNodes(nodeCount + 1);                             // room for one more bubble: no limit on the tree
    if (nodeCount + 1 > nodeCap) { EndRound(true); return; }   // only if the PC runs out of memory

    bool shouldGoRight = newValue > nodes[cur].value;

    if (goRight != shouldGoRight) {                         // wrong move
        PlaySound(sndPop);
        lives[turn]--;
        shakeTimer = 0.4f;
        snprintf(message, sizeof message, T(S_WRONG), newValue,
                 shouldGoRight ? T(S_BIGGER) : T(S_SMALLER), nodes[cur].value,
                 shouldGoRight ? T(S_RIGHT) : T(S_LEFT));
        messageColor = (Color){ 255, 110, 110, 255 };
        messageTimer = 3.5f;
        moveTimer = MOVE_TIME;
        if (lives[turn] <= 0) { EndRound(false); return; }
        return;                                             // same bubble, try again
    }

    int *child = goRight ? &nodes[cur].right : &nodes[cur].left;
    if (*child >= 0) {                                      // keep walking down
        cur = *child;
        snprintf(message, sizeof message, "%s", T(S_GOOD));
        messageColor = LIME;
        messageTimer = 1.2f;
        moveTimer = MOVE_TIME;
        return;
    }

    int idx = nodeCount++;                                  // empty spot: pop it in!
    nodes[idx] = (Node){ newValue, -1, -1, 0, 0, { 0, 0 }, GetTime() };
    *child = idx;
    PlaySound(sndBloop);
    score[turn] += 10;
    placed[turn]++;

    bool heartBonus = (placed[turn] % 10 == 0) && lives[turn] < MAX_LIVES;
    if (heartBonus) lives[turn]++;                          // every 10 bubbles (per player): +1 heart
    NextTurn();                                             // new random bubble for this player
    snprintf(message, sizeof message, "%s", heartBonus ? T(S_HEART_BONUS) : "POP! +10");
    messageColor = GOLD;
    messageTimer = 1.5f;
    moveTimer = MOVE_TIME;
}

// The decision timer ran out: same as a wrong move (lose a heart).
static void TimeUp(void)
{
    PlaySound(sndPop);
    lives[turn]--;
    shakeTimer = 0.4f;
    snprintf(message, sizeof message, "%s", T(S_TIMEUP));
    messageColor = (Color){ 255, 110, 110, 255 };
    messageTimer = 3.0f;
    moveTimer = MOVE_TIME;
    if (lives[turn] <= 0) { EndRound(false); return; }
}

// ----------------------------- screens ---------------------------
static void ScreenMenu(void)
{
    DrawTextCentered("BINARY TREE", SCREEN_W / 2, 90, 80, WHITE);
    DrawTextCentered("BUBBLE POP", SCREEN_W / 2, 175, 80, SKYBLUE);

    float cx = SCREEN_W / 2.0f - 130;
    if (Button((Rectangle){ cx, 320, 260, 58 }, T(S_START)))  screen = SCR_MODE;     // first choose 1 or 2 players
    if (Button((Rectangle){ cx, 395, 260, 58 }, T(S_BOARD)))  screen = SCR_BOARD;
    if (Button((Rectangle){ cx, 470, 260, 58 }, T(S_OPTION))) screen = SCR_OPTIONS;
    if (Button((Rectangle){ cx, 545, 260, 58 }, T(S_EXIT)))   wantsExit = true;
}

// After START: pick single player or 2 players.
static void ScreenMode(void)
{
    DrawTextCentered(T(S_MODE_TITLE), SCREEN_W / 2, 110, 56, WHITE);

    float cx = SCREEN_W / 2.0f - 200;

    if (Button((Rectangle){ cx, 230, 400, 70 }, T(S_ONE_PLAYER)) || IsKeyPressed(KEY_ONE)) {
        numPlayers = 1;
        screen = SCR_INTRO;
        return;
    }
    DrawTextCentered("A / D   or   <- / ->", SCREEN_W / 2, 308, 20, Fade(WHITE, 0.8f));

    if (Button((Rectangle){ cx, 380, 400, 70 }, T(S_TWO_PLAYERS)) || IsKeyPressed(KEY_TWO)) {
        numPlayers = 2;
        screen = SCR_INTRO;
        return;
    }
    DrawText("P1: A / D", (int)cx + 40, 458, 22, P1_COLOR);
    DrawText("P2: <- / ->", (int)cx + 215, 458, 22, P2_COLOR);
    DrawTextCentered(T(S_TWO_RULE), SCREEN_W / 2, 492, 20, Fade(WHITE, 0.8f));

    if (Button((Rectangle){ SCREEN_W / 2.0f - 100, 565, 200, 52 }, T(S_BACK)) || IsKeyPressed(KEY_ESCAPE))
        screen = SCR_MENU;
}

static int draggingSlider = -1;     // which slider is being dragged (-1 = none)

// Draws a slider. Returns true on the frame you let go of it.
static bool Slider(int id, float x, float y, float w, float *value, bool enabled)
{
    Rectangle hit = { x - 14, y - 14, w + 28, 38 };
    bool released = false;
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(GetMousePosition(), hit)) draggingSlider = id;
    if (draggingSlider == id) {
        *value = (GetMouseX() - x) / w;
        if (*value < 0.0f) *value = 0.0f;
        if (*value > 1.0f) *value = 1.0f;
        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) { draggingSlider = -1; released = true; }
    }
    DrawRectangle((int)x, (int)y, (int)w, 10, Fade(WHITE, 0.25f));
    DrawRectangle((int)x, (int)y, (int)(w * *value), 10, enabled ? SKYBLUE : GRAY);
    DrawCircle((int)(x + w * *value), (int)(y + 5), 14, WHITE);
    DrawText(TextFormat("%d%%", (int)(*value * 100.0f + 0.5f)), (int)(x + w + 30), (int)(y - 12), 28, WHITE);
    return released;
}

static void ScreenOptions(void)
{
    DrawText(T(S_OPTIONS_TITLE), 60, 40, 40, WHITE);
    DrawText(T(S_SOUND), 200, 105, 30, GOLD);

    // ---- sound effects ----
    DrawText(T(S_SFX), 200, 175, 28, WHITE);
    if (Button((Rectangle){ 520, 162, 140, 52 }, sfxOn ? "ON" : "OFF")) {
        sfxOn = !sfxOn;
        ApplyVolumes();
        if (sfxOn) PlaySound(sndBloop);
    }
    DrawText(T(S_VOLUME), 200, 245, 28, WHITE);
    if (Slider(0, 520, 256, 300, &sfxVolume, sfxOn)) { ApplyVolumes(); if (sfxOn) PlaySound(sndBloop); }

    // ---- music ----
    DrawText(T(S_MUSIC), 200, 315, 28, WHITE);
    if (Button((Rectangle){ 520, 302, 140, 52 }, musicOn ? "ON" : "OFF")) musicOn = !musicOn;
    DrawText(T(S_VOLUME), 200, 385, 28, WHITE);
    Slider(1, 520, 396, 300, &musicVolume, musicOn);

    ApplyVolumes();     // every frame, so the music changes while you drag

    // ---- language ----
    DrawText(T(S_LANGUAGE), 200, 450, 30, GOLD);
    const char *langNames[LANG_COUNT] = { "ENGLISH", "FILIPINO", "BISAYA" };
    for (int i = 0; i < LANG_COUNT; i++) {
        Rectangle b = { 200.0f + i * 200.0f, 495, 180, 52 };
        if (Button(b, langNames[i])) lang = i;
        if (i == lang) DrawRectangleLinesEx((Rectangle){ b.x - 4, b.y - 4, b.width + 8, b.height + 8 }, 3, GOLD);
    }

    if (Button((Rectangle){ 200, 570, 200, 52 }, T(S_BACK)) || IsKeyPressed(KEY_ESCAPE)) screen = SCR_MENU;
}

static void ScreenBoard(void)
{
    DrawTextCentered(T(S_BOARD_TITLE), SCREEN_W / 2, 50, 56, GOLD);

    DrawText(T(S_COL_RANK),  250, 140, 24, SKYBLUE);
    DrawText(T(S_COL_NAME),  400, 140, 24, SKYBLUE);
    DrawText(T(S_COL_SCORE), 800, 140, 24, SKYBLUE);
    DrawLine(230, 172, 920, 172, Fade(WHITE, 0.5f));

    if (boardCount == 0)
        DrawTextCentered(T(S_BOARD_EMPTY), SCREEN_W / 2, 300, 28, Fade(WHITE, 0.8f));

    for (int i = 0; i < boardCount; i++) {
        int y = 184 + i * 38;
        Color c = (i == lastRank) ? GOLD : WHITE;           // highlight your latest score
        if (i == lastRank) DrawRectangle(230, y - 4, 690, 34, Fade(GOLD, 0.15f));
        DrawText(TextFormat("#%d", i + 1), 250, y, 26, c);
        DrawText(board[i].name, 400, y, 26, c);
        DrawText(TextFormat("%d", board[i].score), 800, y, 26, c);
    }

    if (Button((Rectangle){ SCREEN_W / 2.0f - 100, 580, 200, 52 }, T(S_BACK)) || IsKeyPressed(KEY_ESCAPE))
        screen = SCR_MENU;
}

static void ScreenIntro(void)
{
    DrawText(T(S_INTRO_TITLE), 60, 50, 36, WHITE);
    DrawText(T(S_INTRO_TEXT), 100, 130, 44, SKYBLUE);

    DrawText(T(S_HOWTO), 100, 330, 28, GOLD);
    DrawText(T(S_RULES), 100, 375, 24, WHITE);

    if (Button((Rectangle){ 880, 560, 230, 56 }, T(S_SKIP)) || IsKeyPressed(KEY_ENTER)) {
        nameStep = 0;                                       // start with player 1's name
        screen = SCR_NAME;
    }
}

static void ScreenName(void)
{
    // nameStep 0 = player 1 (or the only player), 1 = player 2
    char *target = (nameStep == 0) ? playerName : playerName2;

    if (numPlayers == 2)
        DrawTextCentered(TextFormat(T(S_PLAYER_N), nameStep + 1), SCREEN_W / 2, 100, 44,
                         nameStep == 0 ? P1_COLOR : P2_COLOR);
    DrawTextCentered(T(S_NAME_TITLE), SCREEN_W / 2, 160, 48, WHITE);
    DrawTextCentered(T(S_NAME_SUB), SCREEN_W / 2, 225, 22, Fade(WHITE, 0.7f));

    Rectangle box = { SCREEN_W / 2.0f - 210, 275, 420, 56 };
    DrawRectangleRec(box, Fade(WHITE, 0.15f));
    DrawRectangleLinesEx(box, 2, (numPlayers == 2 && nameStep == 1) ? P2_COLOR : SKYBLUE);

    int key;
    while ((key = GetCharPressed()) > 0) {
        size_t len = strlen(target);
        if (key >= 32 && key <= 125 && len < NAME_MAX) {
            target[len] = (char)key;
            target[len + 1] = '\0';
        }
    }
    if (IsKeyPressed(KEY_BACKSPACE) || IsKeyPressedRepeat(KEY_BACKSPACE)) {
        size_t len = strlen(target);
        if (len > 0) target[len - 1] = '\0';
    }

    DrawText(target, (int)box.x + 14, (int)box.y + 12, 32, WHITE);
    if (((int)(GetTime() * 2)) % 2 == 0)
        DrawText("_", (int)box.x + 14 + MeasureText(target, 32), (int)box.y + 12, 32, SKYBLUE);

    bool moreNames = (numPlayers == 2 && nameStep == 0);    // player 2 still has to type a name
    if (Button((Rectangle){ SCREEN_W / 2.0f - 120, 380, 240, 56 }, moreNames ? T(S_NEXT) : T(S_NAME_GO))
        || IsKeyPressed(KEY_ENTER)) {
        if (strlen(target) == 0)                            // empty name -> default
            strcpy(target, nameStep == 1 ? "Player 2" : (numPlayers == 2 ? "Player 1" : "Player"));
        if (moreNames) {
            nameStep = 1;
        } else {
            RollRootChoices();
            screen = SCR_ROOT;
        }
    }
}

static void ScreenRoot(void)
{
    DrawTextCentered(T(S_ROOT_TITLE), SCREEN_W / 2, 470, 40, WHITE);
    DrawTextCentered(T(S_ROOT_TIP), SCREEN_W / 2, 530, 20, Fade(WHITE, 0.7f));

    for (int i = 0; i < 3; i++) {
        float cx = 300.0f + i * 276.0f;
        float cy = 280.0f + sinf((float)GetTime() * 2.0f + i) * 10.0f;
        Vector2 c = { cx, cy };
        bool hover = CheckCollisionPointCircle(GetMousePosition(), c, 85);
        DrawBubble(c, hover ? 92.0f : 80.0f, rootChoices[i], hover ? BUB_YELLOW : BUB_BLUE, 1.0f);
        if ((hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) || IsKeyPressed(KEY_ONE + i)) {
            StartRound(rootChoices[i]);
            return;
        }
    }
}

// HUD for one player in 2 player mode. Player 1 sits top-left, player 2 top-right.
static void DrawPlayerHud(int p, bool leftSide)
{
    Color theme = (p == 0) ? P1_COLOR : P2_COLOR;
    const char *name = NameOf(p);
    float ax = leftSide ? 60.0f : (float)SCREEN_W - 60.0f;

    DrawCircle((int)ax, 55, 30, Fade(theme, 0.35f));
    DrawRing((Vector2){ ax, 55 }, 27, 30, 0, 360, 32, theme);
    char initial[2] = { name[0], '\0' };
    DrawTextCentered(initial, (int)ax, 38, 34, WHITE);

    const char *sc = TextFormat(T(S_SCORE), score[p]);
    if (leftSide) {
        DrawText(name, 110, 22, 26, theme);
        DrawText(sc, 110, 56, 24, GOLD);
        DrawLine(100, 50, 330, 50, Fade(WHITE, 0.6f));
    } else {
        DrawText(name, SCREEN_W - 110 - MeasureText(name, 26), 22, 26, theme);
        DrawText(sc, SCREEN_W - 110 - MeasureText(sc, 24), 56, 24, GOLD);
        DrawLine(SCREEN_W - 330, 50, SCREEN_W - 100, 50, Fade(WHITE, 0.6f));
    }

    for (int i = 0; i < MAX_LIVES; i++) {
        float hx = leftSide ? 340.0f + i * 40.0f : (float)SCREEN_W - 340.0f - i * 40.0f;
        DrawHeartIcon(hx, 46.0f, 36.0f, i < lives[p]);
    }
}

// Draws and updates ONE player's tree + controls.
// 1 player: the big tree on the left and the control panel on the right.
// 2 players: p = 0 is the left half, p = 1 is the right half (tree on top, controls underneath).
static void PlayerPanel(int p)
{
    P = &ps[p];
    turn = p;
    bool two = (numPlayers == 2);
    Color theme = two ? (p == 0 ? P1_COLOR : P2_COLOR) : WHITE;

    float dt = GetFrameTime();
    if (messageTimer > 0) messageTimer -= dt;
    if (shakeTimer > 0) shakeTimer -= dt;
    moveTimer -= dt;

    // ---- tree panel ----
    DrawRectangleRec(TREE_AREA, Fade(BLACK, 0.25f));
    LayoutTree();
    bool viewKey = !two ? IsKeyPressed(KEY_TAB) : (p == 0 ? IsKeyPressed(KEY_W) : IsKeyPressed(KEY_UP));
    if (viewKey) overview = !overview;
    if (CheckCollisionPointRec(GetMousePosition(), TREE_AREA)) {
        userZoom += GetMouseWheelMove() * 0.1f;
        if (userZoom < 0.3f) userZoom = 0.3f;
        if (userZoom > 1.6f) userZoom = 1.6f;
    }
    UpdateTreeCamera(dt, false);
    BeginScissorMode((int)TREE_AREA.x, (int)TREE_AREA.y, (int)TREE_AREA.width, (int)TREE_AREA.height);
    BeginMode2D(camera);
    DrawTree(true);
    EndMode2D();
    EndScissorMode();
    DrawRectangleLinesEx(TREE_AREA, 3, theme);
    if (!two) {
        DrawText("TREE", (int)TREE_AREA.x + 12, (int)TREE_AREA.y + 8, 22, Fade(WHITE, 0.8f));
        DrawText(T(S_VIEWHINT), (int)TREE_AREA.x + 12, (int)(TREE_AREA.y + TREE_AREA.height - 26), 16, Fade(WHITE, 0.6f));
    } else {
        DrawText(NameOf(p), (int)TREE_AREA.x + 12, (int)TREE_AREA.y + 8, 22, theme);
        const char *keys = (p == 0) ? "A / D" : "<- / ->";
        DrawText(keys, (int)(TREE_AREA.x + TREE_AREA.width - 12 - MeasureText(keys, 22)), (int)TREE_AREA.y + 8, 22, theme);
        DrawText(TextFormat(T(S_VIEWKEY), p == 0 ? "W" : "UP"),
                 (int)TREE_AREA.x + 12, (int)(TREE_AREA.y + TREE_AREA.height - 26), 16, Fade(WHITE, 0.6f));
    }

    // Keyboard controls:
    //   1 player : A / D  or  LEFT / RIGHT arrows
    //   2 players: player 1 = A / D, player 2 = LEFT / RIGHT arrows
    bool keyLeft, keyRight;
    if (!two) {
        keyLeft  = IsKeyPressed(KEY_LEFT)  || IsKeyPressed(KEY_A);
        keyRight = IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D);
    } else if (p == 0) {
        keyLeft  = IsKeyPressed(KEY_A);
        keyRight = IsKeyPressed(KEY_D);
    } else {
        keyLeft  = IsKeyPressed(KEY_LEFT);
        keyRight = IsKeyPressed(KEY_RIGHT);
    }

    float frac = moveTimer / MOVE_TIME;
    if (frac < 0.0f) frac = 0.0f;
    Color timerColor = frac > 0.5f ? LIME : (frac > 0.25f ? ORANGE : RED);
    float shake = shakeTimer > 0 ? sinf((float)GetTime() * 70.0f) * 8.0f * (shakeTimer / 0.4f) : 0.0f;
    float bob = sinf((float)GetTime() * 3.0f) * 5.0f;
    bool goLeft, goRight;

    if (!two) {
        // ---- control panel (right): LEFT / new bubble / RIGHT ----
        DrawTextCentered(TextFormat(T(S_COMPARE), newValue, nodes[cur].value), 971, 150, 24, GOLD);

        // countdown bar for this decision (green -> orange -> red)
        DrawRectangle(830, 190, 282, 14, Fade(WHITE, 0.2f));
        DrawRectangle(830, 190, (int)(282 * frac), 14, timerColor);
        DrawRectangleLinesEx((Rectangle){ 830, 190, 282, 14 }, 2, WHITE);
        DrawTextCentered(TextFormat("%.1f", moveTimer > 0.0f ? moveTimer : 0.0f), 971, 210, 20, timerColor);
        DrawTextCentered(T(S_LEFT),  865,  245, 22, WHITE);
        DrawTextCentered(T(S_RIGHT), 1077, 245, 22, WHITE);

        DrawBubble((Vector2){ 971 + shake, 330 + bob }, 52, newValue, BUB_PINK, 1.0f);
        DrawTextCentered(T(S_NEWBUBBLE), 971, 410, 22, WHITE);

        goLeft  = ArrowButton((Rectangle){ 830, 295, 70, 70 }, false) || keyLeft;
        goRight = ArrowButton((Rectangle){ 1042, 295, 70, 70 }, true) || keyRight;

        DrawTextCentered("<- / A      D / ->", 971, 445, 18, Fade(WHITE, 0.6f));

        if (messageTimer > 0 && message[0])
            DrawTextCentered(message, 971, 490, 20, messageColor);
    } else {
        // ---- compact controls under this player's tree ----
        int cx = (int)(TREE_AREA.x + TREE_AREA.width / 2.0f);
        DrawTextCentered(TextFormat(T(S_COMPARE), newValue, nodes[cur].value), cx, 536, 22, GOLD);

        DrawRectangle(cx - 130, 566, 260, 10, Fade(WHITE, 0.2f));
        DrawRectangle(cx - 130, 566, (int)(260 * frac), 10, timerColor);
        DrawRectangleLinesEx((Rectangle){ (float)(cx - 130), 566, 260, 10 }, 2, WHITE);

        DrawBubble((Vector2){ cx + shake, 611 + bob * 0.5f }, 30, newValue, BUB_PINK, 1.0f);
        goLeft  = ArrowButton((Rectangle){ (float)(cx - 190), 582, 64, 58 }, false) || keyLeft;
        goRight = ArrowButton((Rectangle){ (float)(cx + 126), 582, 64, 58 }, true) || keyRight;

        if (messageTimer > 0 && message[0])                 // feedback shows inside this player's tree panel
            DrawTextCentered(message, cx, (int)TREE_AREA.y + 36, 20, messageColor);
    }

    if (goLeft)       MakeMove(false);
    else if (goRight) MakeMove(true);
    else if (moveTimer <= 0.0f) TimeUp();
}

static void ScreenPlay(void)
{
    if (IsKeyPressed(KEY_ESCAPE)) { screen = SCR_MENU; return; }

    if (numPlayers == 1) {
        P = &ps[0];
        turn = 0;
        // ---- HUD (top-left: avatar, name, score) ----
        DrawCircle(60, 55, 30, Fade(SKYBLUE, 0.35f));
        DrawRing((Vector2){ 60, 55 }, 27, 30, 0, 360, 32, SKYBLUE);
        char initial[2] = { playerName[0], '\0' };
        DrawTextCentered(initial, 60, 38, 34, WHITE);
        DrawText(playerName, 110, 22, 26, WHITE);
        DrawText(TextFormat(T(S_SCORE), score[0]), 110, 56, 24, GOLD);
        DrawLine(100, 50, 330, 50, Fade(WHITE, 0.6f));

        // ---- hearts (top-right), your full_heart / empty_heart art ----
        for (int i = 0; i < MAX_LIVES; i++)
            DrawHeartIcon(930.0f + i * 70.0f, 46.0f, 56.0f, i < lives[0]);

        DrawTextCentered(TextFormat(T(S_PLACED), nodeCount - 1), 570, 30, 24, WHITE);
        PlayerPanel(0);
    } else {
        // ---- 2 players, split screen: player 1 left, player 2 right, round timer in the middle ----
        DrawPlayerHud(0, true);
        DrawPlayerHud(1, false);

        roundTimer -= GetFrameTime();
        if (roundTimer < 0.0f) roundTimer = 0.0f;
        int secs = (int)ceilf(roundTimer);
        DrawTextCentered(TextFormat("%d:%02d", secs / 60, secs % 60), SCREEN_W / 2, 18, 44,
                         roundTimer > 10.0f ? WHITE : RED);

        PlayerPanel(0);
        if (screen != SCR_PLAY) return;         // player 1 ran out of hearts
        PlayerPanel(1);
        if (screen != SCR_PLAY) return;         // player 2 ran out of hearts
        if (roundTimer <= 0.0f) EndRound(true); // time is up: the higher score wins
    }
}

static void ScreenOver(void)
{
    if (numPlayers == 1) {
        DrawTextCentered(won ? T(S_WIN) : T(S_LOSE), SCREEN_W / 2, 110, 80, won ? GOLD : (Color){ 255, 110, 110, 255 });
        DrawTextCentered(TextFormat(T(S_FINAL), playerName, score[0]), SCREEN_W / 2, 220, 36, WHITE);
        DrawTextCentered(won ? T(S_WIN_MSG) : T(S_LOSE_MSG), SCREEN_W / 2, 280, 26, Fade(WHITE, 0.8f));
        if (lastRank >= 0)
            DrawTextCentered(TextFormat(T(S_NEWBEST), lastRank + 1), SCREEN_W / 2, 322, 26, GOLD);
    } else {
        if (winnerIdx < 0)
            DrawTextCentered(T(S_DRAW), SCREEN_W / 2, 100, 64, GOLD);
        else
            DrawTextCentered(TextFormat(T(S_PLAYER_WINS), NameOf(winnerIdx)), SCREEN_W / 2, 100, 64, GOLD);
        DrawTextCentered(TextFormat(T(S_FINAL), playerName,  score[0]), SCREEN_W / 2, 200, 34, P1_COLOR);
        DrawTextCentered(TextFormat(T(S_FINAL), playerName2, score[1]), SCREEN_W / 2, 245, 34, P2_COLOR);
        if (won)        // ended by time
            DrawTextCentered(T(S_TIME_OVER), SCREEN_W / 2, 304, 26, Fade(WHITE, 0.8f));
        else if (winnerIdx >= 0)    // somebody lost all their hearts
            DrawTextCentered(TextFormat(T(S_OUT_HEARTS), NameOf(1 - winnerIdx)), SCREEN_W / 2, 304, 26, Fade(WHITE, 0.8f));
    }

    float cx = SCREEN_W / 2.0f - 150;
    if (Button((Rectangle){ cx, 370, 300, 58 }, T(S_AGAIN))) { RollRootChoices(); screen = SCR_ROOT; }
    if (Button((Rectangle){ cx, 445, 300, 58 }, T(S_BOARD))) screen = SCR_BOARD;
    if (Button((Rectangle){ cx, 520, 300, 58 }, T(S_MENU)))  screen = SCR_MENU;
}

// ----------------------------- main ------------------------------
int main(void)
{
    InitWindow(SCREEN_W, SCREEN_H, "Binary Tree Bubble Pop");
    ChangeDirectory(GetApplicationDirectory());     // load music / art / leaderboard from the exe's folder, wherever you launch it
    for (int up = 0; up < 3; up++) {                // look in the exe folder, then up to 3 parent folders
        if (FileExists("mainsong.mp3") || FileExists("mainsong.ogg") || FileExists("mainsong.wav")) break;
        ChangeDirectory("..");
    }
    TraceLog(LOG_INFO, "CWD: %s", GetWorkingDirectory());

    // your art (PNG files in the "assets" folder, or next to the game)
    texBubble[BUB_BLUE]   = LoadArt("blue_bubble");
    texBubble[BUB_YELLOW] = LoadArt("yellow_bubble");
    texBubble[BUB_PINK]   = LoadArt("pink_bubble");
    texHeartFull          = LoadArt("full_heart");
    texHeartEmpty         = LoadArt("empty_heart");
    texBackground         = LoadArt("background");

    InitAudioDevice();
    SetMasterVolume(1.0f);                          // sfx and music have their own volumes (ApplyVolumes)
    sndBloop = MakeSound(350.0f, 1000.0f, 0.18f, 0.6f, 0.0f, 6.0f);   // rising "bloop"
    sndPop   = MakeSound(600.0f, 100.0f, 0.15f, 0.7f, 0.55f, 10.0f);  // noisy "pop"

    char menuName[64], gameName[64];
    bool showDebug = true;                          // F1 hides/shows the music status line at the bottom
    bgmMenu = LoadBgm("mainsong", menuName, sizeof menuName);
    bgmMenu.looping = true;

    bgmGame = LoadBgm("maingame", gameName, sizeof gameName);
    bgmGame.looping = true;
    ApplyVolumes();                                 // sets sfx + music volumes from the OPTION settings

    if (bgmMenu.frameCount == 0) printf("WARNING: mainsong (.ogg / .mp3) did not load (check the file name and folder)\n");
    if (bgmGame.frameCount == 0) printf("WARNING: maingame (.ogg / .mp3) did not load (check the file name and folder)\n");

    currentMusic = &bgmMenu;                        // menu song starts as soon as the game opens
    PlayMusicStream(bgmMenu);

    SetExitKey(KEY_NULL);               // ESC goes back instead of closing
    SetTargetFPS(60);
    InitBackground();
    LoadBoard();

    while (!WindowShouldClose() && !wantsExit) {
        UpdateBackgroundMusic();
        BeginDrawing();
        DrawBackground();
        switch (screen) {
            case SCR_MENU:    ScreenMenu();    break;
            case SCR_MODE:    ScreenMode();    break;
            case SCR_OPTIONS: ScreenOptions(); break;
            case SCR_BOARD:   ScreenBoard();   break;
            case SCR_INTRO:   ScreenIntro();   break;
            case SCR_NAME:    ScreenName();    break;
            case SCR_ROOT:    ScreenRoot();    break;
            case SCR_PLAY:    ScreenPlay();    break;
            case SCR_OVER:    ScreenOver();    break;
        }
        if (IsKeyPressed(KEY_F1)) showDebug = !showDebug;
        if (showDebug && currentMusic)
            DrawText(TextFormat("music: %s | loaded: %d | playing: %d | time: %.1f s",
                                currentMusic == &bgmGame ? gameName : menuName,
                                currentMusic->frameCount > 0,
                                IsMusicStreamPlaying(*currentMusic),
                                GetMusicTimePlayed(*currentMusic)),
                     10, SCREEN_H - 22, 16, Fade(YELLOW, 0.9f));
        EndDrawing();
    }

    #undef nodes
    for (int i = 0; i < 2; i++) free(ps[i].nodes);
    for (int i = 0; i < 3; i++) if (texBubble[i].id > 0) UnloadTexture(texBubble[i]);
    if (texHeartFull.id > 0)  UnloadTexture(texHeartFull);
    if (texHeartEmpty.id > 0) UnloadTexture(texHeartEmpty);
    if (texBackground.id > 0) UnloadTexture(texBackground);
    UnloadSound(sndBloop);
    UnloadSound(sndPop);
    UnloadMusicStream(bgmMenu);
    UnloadMusicStream(bgmGame);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}
