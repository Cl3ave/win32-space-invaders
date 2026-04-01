#ifndef GAME_H
#define GAME_H

#include "window.h"

#define GAME_PLAY 0
#define GAME_PAUSE 1
#define GAME_OVER 2

#define ENEMYBULLETBUFFERSIZE 8

typedef struct
{
	RECT rect;
	int hp;
	float movTimer;
	float movTime;
	int speed;
	int x;
	int y;
	int sizeX;
	int sizeY;
} Player;

typedef struct
{
	int destroyed;
	RECT rect;
	int columnIndex;
	int rowIndex;
	int x;
	int y;
} Enemy;

typedef struct
{
	Enemy* enemies;
	unsigned int currentEnemycount;

	int column;
	int row;
	int dir;

	unsigned int mostLeftEnemy;
	unsigned int mostRightEnemy;
	unsigned int closestRowIndex;

	float stepTimer;
	float stepTime;
	unsigned int moveAmount;

	int size;
	unsigned int enemyXOffset;
	unsigned int enemyYOffset;

	int currentWave;
	int shootChance;
	int shootChanceIncrementByWave;
	float minshootDelay;
	float minShootTimer;
	float timePassed;
	float timeShorter;
	float timeShorterIncrementByWave;
} EnemyWave;

typedef struct
{
	int available;
	int speed;
	int x;
	int y;
	int sX;
	int sY;
	RECT rect;
} Bullet;

extern unsigned int GAMESTATE;
extern unsigned int gameMainSize;

extern Player player;
extern Bullet playerBullet;
extern EnemyWave wave;
extern Bullet enemyBulletBuffer[ENEMYBULLETBUFFERSIZE];
extern int bulletCount;
extern unsigned int waveEdgeOffset;
extern unsigned int rowIndexToLose;

extern RECT GameVisualRect;

void MoveEnemies();
void WaveNextRow();
void NextWave();
void DestroyEnemy(int ind);
void Restart();
void InitializeGame();
void GameLoop(float dt);
void Clear();

void OnResize(int w, int h);

void SetGameRect(RECT* rect, unsigned int x, unsigned int y, unsigned int sx, unsigned int sy);
void CalculateGameVisualRect(int w, int h);
int RectOverlap(const RECT* a, const RECT* b);

#endif