#include <gb/gb.h>
#include <gbdk/console.h>
#include <stdio.h>
#include <rand.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>


#define EnemSpawnCount 4

unsigned char Testing[] =
{
 0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
 0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF
};

unsigned char player[] =
{
 0xFF,0xFF,0x38,0x38,0x3E,0x3E,0xA3,0x7F,
 0xA3,0x7F,0x3E,0x3E,0x38,0x38,0xFF,0xFF
};


unsigned char Enemy[] =
{
 0xF6,0x76,0xDB,0xAD,0x9A,0xE6,0x57,0x79,
 0xA1,0xDE,0x85,0xFF,0xB6,0xDA,0x6C,0x6C
};

unsigned char Bullet[] =
{
 0x00,0x00,0x20,0x60,0x50,0x30,0x7F,0xCF,
 0x7F,0xCF,0x50,0x30,0x20,0x60,0x00,0x00
};
// Var For TileLoops
int TileLocation = 3;

int PlayerTile = 0;

int BulletTile = 1;

int TestingTile = 2;

int TileAmount = 4 + EnemSpawnCount;
// Var Vor PlayerPos
int PlayerPosH = 60; 
int PlayerPosW = 20;
int PlayerSize = 8;
int PlayerSpeedMult = 2;
int velocityY = 0;

// Var For Bullet
int BulletPosH = 0;
int BulletPosW = 0;
int BulletSpeed = 15;
int BulletSize = 8;
bool BullActive = false;
//Vars For EnemyPos

// Var For Testing 
int TestingPosH = 0;
int TestingPosW = 0;
int TestingSize = 8;


int EnemPosH[EnemSpawnCount] = {0};
int EnemPosW[EnemSpawnCount] = {0};
int EnemSize = 8;

// Var For Enem Movement
int EnemSpeed = 2;

// Var For Spaws 
int MaxSpawnPosH = 100;
int MinSpawnPosH = 16;
int MaxSpawnPosW = 180;
int MinSpawnPosW = 160;

// Var For Score
int hit = 000;
int hitcounter = 0;


// Var input


//Helper 
void init_scene(void);
void MoveEnem(void);
void GetSpawn(void);
void CheckColl(void);
void PlayerInput(void);
void Shoot(void);
void clearscene (void);
int GameOver (void);
void SpeedUplvlone(void);



void main (void)
{
DISPLAY_ON;
SHOW_SPRITES;
init_scene();
// Level One 
while(1)
{
MoveEnem();
move_sprite(PlayerTile, PlayerPosW, PlayerPosH);
PlayerInput();
Shoot();
PlayerPosH += velocityY * PlayerSpeedMult;
// Check Speed of Enemy
SpeedUplvlone();
CheckColl();
// Print Scores
gotoxy(0,0);
printf("Hits: %d", hit);


wait_vbl_done();
}
}




void init_scene(void)
{
// Set Sprite data 
set_sprite_data(PlayerTile,1, player);
set_sprite_tile(PlayerTile, PlayerTile);
set_sprite_data(BulletTile, 1, Bullet);
set_sprite_tile(BulletTile, BulletTile);
set_sprite_data(TestingTile, 1, Testing);
set_sprite_tile(TestingTile, TestingTile);
move_sprite(BulletTile, 0, 0);
move_sprite(TestingTile , TestingPosW, TestingPosH);
move_sprite(PlayerTile, PlayerPosW, PlayerPosH);
// Set Data For 4 enemys 
for(int i = TileLocation; i <= EnemSpawnCount; i++)
{
set_sprite_data(i, 1, Enemy);
set_sprite_tile(i, i);
}
// Move Enemy Sprite
int EnemCount = 0;
int EnemPos[EnemSpawnCount];
for(int i = TileLocation; i <= EnemSpawnCount; i++)
{
EnemPos[EnemCount] = EnemPosH[EnemCount];
move_sprite(i, EnemPosW[EnemCount] , EnemPos[EnemCount]);
EnemPos[EnemCount] += EnemSize;
EnemPos[EnemCount] = EnemPosH[EnemCount];
}

}

void MoveEnem(void)
{
int EnemCount = 0;
int EnemPos[EnemSpawnCount] = {0};
for(int i = TileLocation; i <= EnemSpawnCount; i++)
{
// move Enemy From Right To left 
EnemPos[EnemCount] = EnemPosH[EnemCount];
EnemPosW[EnemCount] -= EnemSpeed;
move_sprite(i, EnemPosW[EnemCount], EnemPos[EnemCount]);
EnemCount++;
}
GetSpawn();
}


void GetSpawn(void)
{

for(int Enems = 0;Enems <= EnemSpawnCount; Enems++)
{
if (EnemPosW[Enems] <=0)
{
EnemPosH[Enems]= rand() % (MaxSpawnPosH + MinSpawnPosH + 1)+MinSpawnPosH;
EnemPosW[Enems] = rand() % (MaxSpawnPosW + MinSpawnPosW + 1) + MinSpawnPosW;

}
}

}

void CheckColl(void)
{
for(int Enem = 0; Enem <= EnemSpawnCount; Enem++)
{
if (PlayerPosW < EnemPosW[Enem] + EnemSize &&
 PlayerPosW + PlayerSize > EnemPosW[Enem] &&
 PlayerPosH < EnemPosH[Enem] + EnemSize &&
 PlayerPosH + PlayerSize > EnemPosH[Enem])
{	
	while (GameOver() != 1)
	{
		EnemSpeed = 2;
		GameOver ();
		gotoxy(0,0);
		printf("               ");
	}
}
if (BullActive == true && BulletPosW <= EnemPosW[Enem] + EnemSize &&
 BulletPosW + BulletSize >= EnemPosW[Enem] &&
 BulletPosH <= EnemPosH[Enem] + EnemSize &&
 BulletPosH + BulletSize >= EnemPosH[Enem])
{
 BullActive = false; // <-- WICHTIG: Schuss wieder freigeben!
 BulletPosW = 0;
 EnemPosH[Enem] = (rand() % (MaxSpawnPosH - MinSpawnPosH + 1)) + MinSpawnPosH;
 EnemPosW[Enem] = (rand() % (MaxSpawnPosW - MinSpawnPosW + 1)) + MinSpawnPosW;
 hit++;
 hitcounter++;
}
}
}


void PlayerInput(void)
{
int keys = joypad();
if(keys & J_UP && PlayerPosH >= 16)
{
velocityY = -1;
}
else if(keys & J_DOWN && PlayerPosH <= 144)
{
velocityY = 1;
}
else 
{
velocityY = 0;
}

if ((keys & J_B) &&(BullActive == false))
{
BulletPosH = PlayerPosH;
BulletPosW = PlayerPosW;
BullActive = true;
}
}


void Shoot(void)
{
if(BullActive == true)
{
BulletPosW += BulletSpeed;
move_sprite(BulletTile, BulletPosW, BulletPosH);
if (BulletPosW >= 160)
{
BulletPosW = 0;
BullActive = false;
}
}
}


void clearscene (void)
{
	for(int i = 0; i <= TileAmount; i++)
	{
		move_sprite(i, 0, 0);
	}
}

void setscene(void)
{
GetSpawn();
 PlayerPosH = 60; 
 PlayerPosW = 20;
 
}

int GameOver (void)
{
int keys = joypad();
clearscene();
hit = 000;
gotoxy(5,10);
printf("Game Over\nPress A To Restart");
if(keys & J_A)
{
gotoxy(5,10);
printf("          \n                   ");
PlayerPosH = 60; 
PlayerPosW = 20;
return 1;
}

return 0;
}


void SpeedUplvlone(void)
{
int nextSpeed = 20;
	if(hitcounter >= nextSpeed)
	{
		EnemSpeed++;
		hitcounter = 0;
	}
}
