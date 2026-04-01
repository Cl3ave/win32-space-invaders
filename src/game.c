#include "game.h"

int GAMESTATE = GAME_PLAY;
unsigned int gameMainSize = 100;
Player player;
Bullet playerBullet = { 0, -2, 0, 0, 1, 1, { 0 } };
EnemyWave wave;
Bullet enemyBulletBuffer[ENEMYBULLETBUFFERSIZE];
int bulletCount = 0;

unsigned int waveEdgeOffset = 1;
unsigned int rowIndexToLose = 11;
extern RECT GameVisualRect = { 0 };

void MoveEnemies()
{
    int index = wave.dir > 0 ? wave.mostRightEnemy : wave.mostLeftEnemy;
    int gamePosX = wave.enemies[index].x;
    gamePosX += wave.dir * wave.moveAmount;

    if (gamePosX < waveEdgeOffset)
    {
        gamePosX = waveEdgeOffset;
        WaveNextRow();
        return;
    }
    else if (gamePosX > gameMainSize - waveEdgeOffset - wave.size)
    {
        gamePosX = gameMainSize - waveEdgeOffset - wave.size;
        WaveNextRow();
        return;
    }

    for (unsigned int i = 0; i < wave.row * wave.column; i++)
    {
        wave.enemies[i].x += wave.dir * wave.moveAmount;
        SetGameRect(&wave.enemies[i].rect, wave.enemies[i].x, wave.enemies[i].y, wave.size, wave.size);
    }
}

void WaveNextRow()
{
    wave.dir = -1 * wave.dir;

    wave.closestRowIndex++;
    if (wave.closestRowIndex >= rowIndexToLose)
    {
        GAMESTATE = GAME_OVER;
        return;
    }

    for (unsigned int i = 0; i < wave.row * wave.column; i++)
    {
        wave.enemies[i].y += wave.enemyYOffset + wave.size;
        wave.enemies[i].rowIndex++;
        SetGameRect(&wave.enemies[i].rect, wave.enemies[i].x, wave.enemies[i].y, wave.size, wave.size);
    }
}

void NextWave()
{
    wave.shootChance += wave.shootChanceIncrementByWave;
    wave.timePassed = 0.f;
    wave.timeShorter += wave.timeShorterIncrementByWave;
    wave.currentWave++;

    for (size_t i = 0; i < ENEMYBULLETBUFFERSIZE; i++)
        enemyBulletBuffer[i].available = 0;

    for (int y = 0; y < wave.row; y++)
    {
        for (int x = 0; x < wave.column; x++)
        {
            int ind = y * wave.column + x;
            wave.enemies[ind].destroyed = 0;
            wave.enemies[ind].x = (x * (wave.enemyXOffset + wave.size) + waveEdgeOffset);
            wave.enemies[ind].y = (y * (wave.enemyYOffset + wave.size) + waveEdgeOffset);
            wave.enemies[ind].columnIndex = x;
            wave.enemies[ind].rowIndex = y;
            wave.enemies[ind].rect = (RECT){ 0 };

            SetGameRect(&wave.enemies[ind].rect, wave.enemies[ind].x, wave.enemies[ind].y, wave.size, wave.size);
        }
    }
    wave.currentEnemycount = wave.row * wave.column;
    wave.mostLeftEnemy = 0;
    wave.mostRightEnemy = wave.currentEnemycount - 1;
    wave.closestRowIndex = wave.row - 1;
    wave.dir = 1;
}

void DestroyEnemy(int ind)
{
    wave.enemies[ind].destroyed = 1;
    wave.currentEnemycount--;

    if (wave.currentEnemycount <= 0)
        NextWave();

    int closestRow = 0;
    int mostLeft = wave.mostLeftEnemy;
    int lx = wave.column;
    int mostRight = wave.mostRightEnemy;
    int rx = 0;
    for (int y = 0; y < wave.row; y++)
    {
        for (int x = 0; x < wave.column; x++)
        {
            int newInd = y * wave.column + x;
            if (wave.enemies[newInd].destroyed) continue;

            if (wave.enemies[newInd].rowIndex > closestRow)
            {
                closestRow = wave.enemies[newInd].rowIndex;
            }

            if(wave.mostLeftEnemy == ind)
            if (x < lx)
            {
                lx = x;
                mostLeft = newInd;
            }

            if (wave.mostRightEnemy == ind)
            if (x > rx)
            {
                rx = x;
                mostRight = newInd;
            }
        }
    }

    wave.mostLeftEnemy = mostLeft;
    wave.mostRightEnemy= mostRight;
    wave.closestRowIndex = closestRow;
}

void Restart()
{
    Clear();

    InitializeGame();
}

void InitializeGame()
{
    GAMESTATE = GAME_PLAY;

    player = (Player){ { 0 }, 3 , 0.f , 0.04f , 2, 0, 0, 6 , 4 };
    wave = (EnemyWave){ NULL, 0, 11, 7, 1, 0, 0, 0, 0.f, 1.5f, 2, 5, 2, 3, 0, 1, 2, 0.1f, 0.f, 0.f, 0.05f, 0.05f};

    playerBullet.available = 0;
    for (size_t i = 0; i < ENEMYBULLETBUFFERSIZE; i++)
        enemyBulletBuffer[i].available = 0;

    CalculateGameVisualRect(width, height);

    player.x = (gameMainSize / 2) - (player.sizeX / 2);
    player.y = gameMainSize - player.sizeY - 1;
    SetGameRect(&player.rect, player.x, player.y, player.sizeX, player.sizeY);

    wave.enemies = malloc(sizeof(Enemy) * wave.row * wave.column);

    for (int y = 0; y < wave.row; y++)
    {
        for (int x = 0; x < wave.column; x++)
        {
            int ind = y * wave.column + x;
            wave.enemies[ind].destroyed = 0;
            wave.enemies[ind].x = (x * (wave.enemyXOffset + wave.size) + waveEdgeOffset);
            wave.enemies[ind].y = (y * (wave.enemyYOffset+ wave.size) + waveEdgeOffset);
            wave.enemies[ind].columnIndex = x;
            wave.enemies[ind].rowIndex = y;
            wave.enemies[ind].rect = (RECT){ 0 };

            SetGameRect(&wave.enemies[ind].rect, wave.enemies[ind].x, wave.enemies[ind].y, wave.size, wave.size);
        }
    }
    wave.currentEnemycount = wave.row * wave.column;
    wave.mostLeftEnemy = 0;
    wave.mostRightEnemy = wave.currentEnemycount - 1;
    wave.closestRowIndex = wave.row - 1;
    wave.dir = 1;
}

void GameLoop(float dt)
{
    int dir = 0;
    if (
        (GetAsyncKeyState(VK_LEFT) & 0x8000)
        ||
        (GetAsyncKeyState('a') & 0x8000)
        ||
        (GetAsyncKeyState('A') & 0x8000))
    {
        dir += -1;
    }
    if (
        (GetAsyncKeyState(VK_RIGHT) & 0x8000)
        ||
        (GetAsyncKeyState('d') & 0x8000)
        ||
        (GetAsyncKeyState('D') & 0x8000))
    {
        dir += 1;
    }
    if ((GetAsyncKeyState(' ') & 0x8000) && !playerBullet.available)
    {
        playerBullet.available = 1;
        playerBullet.x = player.x + (float)(player.sizeX - playerBullet.sX) / 2.f;
        playerBullet.y = player.y + (float)(player.sizeX - playerBullet.sY)/2.f;
        SetGameRect(&playerBullet.rect, playerBullet.x, playerBullet.y, playerBullet.sX, playerBullet.sY);
    }

    static int prevP = 0;
    int currP = (GetAsyncKeyState('p') & 0x8000) || (GetAsyncKeyState('P') & 0x8000);
    if (currP && !prevP)
    {
        if (GAMESTATE == GAME_PLAY)
            GAMESTATE = GAME_PAUSE;
        else if (GAMESTATE == GAME_PAUSE)
            GAMESTATE = GAME_PLAY;
    }
    prevP = currP;

    if (GAMESTATE == GAME_PAUSE) return;

    player.movTimer += dt;
    if (player.movTimer > player.movTime)
    {
        player.movTimer -= player.movTime;

        player.x += dir * player.speed;

        if (player.x < 0)
            player.x = 0;
        else if (player.x > gameMainSize - player.sizeX)
            player.x = gameMainSize - player.sizeX;

        SetGameRect(&player.rect, player.x, player.y, player.sizeX, player.sizeY);
    }

    if (playerBullet.available)
    {
        playerBullet.y += playerBullet.speed;

        if (playerBullet.y <= 0)
            playerBullet.available = 0;

        if(playerBullet.available)
        for (size_t i = 0; i < wave.row * wave.column; i++)
        {
            if (!wave.enemies[i].destroyed)
            if (RectOverlap(&playerBullet.rect, &wave.enemies[i].rect))
            {
                playerBullet.available = 0;

                DestroyEnemy(i);
                return;
            }
        }
        SetGameRect(&playerBullet.rect, playerBullet.x, playerBullet.y, playerBullet.sX, playerBullet.sY);
    }

    wave.timePassed += dt;

    wave.stepTimer += dt;
    float calculatedStepTime = wave.stepTime / (1 + wave.timeShorter * wave.timePassed);
    if (wave.stepTimer > calculatedStepTime)
    {
        wave.stepTimer -= calculatedStepTime;
        MoveEnemies();
    }

    wave.minShootTimer += dt;
    if (wave.minShootTimer > wave.minshootDelay)
    {
        wave.minShootTimer -= wave.minshootDelay;

        if (bulletCount < ENEMYBULLETBUFFERSIZE)
        {
            int r = rand() % 100;
            if (r < wave.shootChance)
            {
                int m = rand() % wave.currentEnemycount;
                for (size_t i = 0; i < wave.row * wave.column; i++)
                {
                    if (wave.enemies[i].destroyed) continue;
                    if (m == 0)
                    {
                        //SHOOOOOOOT
                        for (size_t j = 0; j < ENEMYBULLETBUFFERSIZE; j++)
                        {
                            if (enemyBulletBuffer[j].available) continue;

                            bulletCount++;
                            enemyBulletBuffer[j].available = 1;
                            enemyBulletBuffer[j].speed = 1;
                            enemyBulletBuffer[j].sX = 1;
                            enemyBulletBuffer[j].sY = 1;
                            enemyBulletBuffer[j].x = wave.enemies[i].x + (float)(wave.size - enemyBulletBuffer[j].sX) / 2.f;
                            enemyBulletBuffer[j].y = wave.enemies[i].y + (float)(wave.size - enemyBulletBuffer[j].sY) / 2.f;
                            SetGameRect(&enemyBulletBuffer[j].rect, enemyBulletBuffer[i].x, enemyBulletBuffer[j].y, enemyBulletBuffer[j].sX, enemyBulletBuffer[j].sY);
                            break;
                        }
                        break;
                    }
                    m--;
                }
            }
        }
    }
    
    

    for (size_t i = 0; i < ENEMYBULLETBUFFERSIZE; i++)
    {
        enemyBulletBuffer[i].y += enemyBulletBuffer[i].speed;

        if (enemyBulletBuffer[i].y > gameMainSize - enemyBulletBuffer[i].sY)
        {
            bulletCount--;
            enemyBulletBuffer[i].available = 0;
        }
        SetGameRect(&enemyBulletBuffer[i].rect, enemyBulletBuffer[i].x, enemyBulletBuffer[i].y, enemyBulletBuffer[i].sX, enemyBulletBuffer[i].sY);

        if (!enemyBulletBuffer[i].available) continue;
        if (RectOverlap(&player.rect, &enemyBulletBuffer[i].rect))
        {
            enemyBulletBuffer[i].available = 0;
            bulletCount--;

            player.hp--;
            if (player.hp <= 0)
            {
                GAMESTATE = GAME_OVER;
            }
            return;
        }
    }
}

void Clear()
{
    free(wave.enemies);
}

void OnResize(int w, int h)
{
    SetGameRect(&player.rect, player.x, player.y, player.sizeX, player.sizeY);

    for (int i = 0; i < wave.currentEnemycount; i++)
    {
        SetGameRect(&wave.enemies[i].rect, wave.enemies[i].x, wave.enemies[i].y, wave.size, wave.size);
    }

    CalculateGameVisualRect(w, h);
}

void SetGameRect(RECT* rect, unsigned int x, unsigned int y, unsigned int sx, unsigned int sy)
{
    unsigned int m = min(width, height);
    unsigned int xOffset = (width - m) / 2.f;
    unsigned int yOffset = (height - m) / 2.f;
    float scale = (float)m / (float)gameMainSize;

    rect->left = x * scale + xOffset;
    rect->top = y * scale + yOffset;
    rect->right = (x + sx) * scale + xOffset;
    rect->bottom = (y + sy) * scale + yOffset;
}

void CalculateGameVisualRect(int w, int h)
{
    unsigned int m = min(width, height);
    unsigned int xOffset = (w - m) / 2.f;
    unsigned int yOffset = (h - m) / 2.f;
    GameVisualRect.left = xOffset;
    GameVisualRect.top = yOffset;
    GameVisualRect.right = m + xOffset;
    GameVisualRect.bottom = m + yOffset;
}

int RectOverlap(const RECT* a, const RECT* b)
{
    return !(
        a->right <= b->left ||
        a->left >= b->right ||
        a->bottom <= b->top ||
        a->top >= b->bottom
        );
}