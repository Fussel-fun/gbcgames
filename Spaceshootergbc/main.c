#include <gb/gb.h>
#include <gbdk/console.h>
#include <stdio.h>
#include <rand.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <gb/cgb.h>
#include "hUGEDriver.h"




#define EnemSpawnCount 4
#define MaxEnemyCount 15

// Palette 0 für den Spieler (Farbe 0 = transparent)
const palette_color_t PlayerPalette[] = {
    RGB_YELLOW,                  // Index 0: Transparent
    RGB_YELLOW,          // Index 1
    RGB_BLUE,           // Index 2
    RGB_DARKBLUE        // Index 3
};

const palette_color_t EnemyPalette[] = {
	0,
	RGB(11,0,11), 
	RGB_DARKBLUE,
	RGB(0,0,20)
};

const palette_color_t ExplosionPalette[] = {
	RGB_RED,
	RGB_YELLOW,
	RGB_ORANGE,
	RGB_DARKRED
};

extern const hUGESong_t song;


// Define BG Pallet
const palette_color_t Bkgpalette[] = {
	RGB (0, 0, 6),     // Index 0 BG COLOR (NightBlue )
	RGB_LIGHTGRAY, // Index 1 AA / Schatten
	RGB_DARKGRAY,  // Index 2 SCHATTEN 
	RGB_WHITE      // Index 3 TEXTCOLOR
};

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

unsigned char Invince[] =
{
  0x3C,0x3C,0x76,0x4A,0xC3,0xBD,0xA5,0xDB,
  0xD9,0xA7,0xC3,0xBD,0x66,0x5A,0x3C,0x3C
};

unsigned char InvinceFX[] =
{
  0xF7,0x00,0x89,0x00,0x42,0x00,0x81,0x00,
  0x81,0x00,0x83,0x00,0xA1,0x00,0xDF,0x00
};

unsigned char bomb[] =
{
  0x31,0x31,0x4B,0x7B,0xB5,0xCF,0xC1,0xBF,
  0x85,0xFB,0x87,0xFD,0x4B,0x7B,0x31,0x31
};

unsigned char Explosion[] =
{
  0x55,0xFF,0xAE,0xAB,0x41,0xC1,0xC2,0x83,
  0x43,0xC1,0x82,0x83,0x75,0xD5,0xAA,0xFF
};

// Var For TileLoops
int TileLocation = 5;

int PlayerTile = 23;

int BulletTile = 1;

int InvinceTile = 3;
int InvinceEffectTile = 0;

int ExplosionTile = 4;
int BombTile = 22;
int TestingTile = 2;

int TileAmount = 24;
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
//Vars For Bomb
int BombPosH = 0;
int BombPosW = 0;
int BombSize = 8;
int BombCool = 150;
bool CollectedBomb = false;

int TestingPosH = 0;
int TestingPosW = 0;
int TestingSize = 8;

// Var For Testing 
int EnemPosH[MaxEnemyCount] = {0};
int EnemPosW[MaxEnemyCount] = {0};
int EnemSize = 8;
int EnemyCount = 0;
// Var For Enem Movement
int EnemSpeed = 2;

// Var For Spaws 
int MaxSpawnPosH = 152;
int MinSpawnPosH = 16;
int MaxSpawnPosW = 180;
int MinSpawnPosW = 168;

// Var For Score
int score = 000;
int scorecount = 10;
int framecounter = 0;
int timescore = 0;
int hitcounter = 0;
int hscore = 0;


// Var Collect
int CollectCooldown = 600;  // Per Frame
int InvincePosW = 160;
int InvincePosH = 0;
int InvinceFXPosW = 0;
int InvinceFXPosH = 0;
int InvinceCool = 300;

bool CollectedInvince = false;
int InvinceCDown = 0;
int BombCDown = 0;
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
//POWERUP
void GetSpawnInvince (void);
void GetSpawnBomb(void);
void Collection(void);
//SFX
void play_explosion(void);
void play_death(void);
void play_collect(void);
void play_pew(void);


void main (void)
{
	DISPLAY_ON;
	SHOW_SPRITES;
	// This enables Sound
	// these registers must be in this specific order!
	NR52_REG = 0x80; // is 1000 0000 in binary and turns on sound
	NR51_REG = 0xFF; // is 1111 1111 in binary, select which chanels we want to use in this case all of them. One bit for the L one bit for the R of all four channels
	NR50_REG = 0x77; // sets the volume for both left and right channel just set to max 0x77

    __critical {
        hUGE_init(&song);
        add_VBL(hUGE_dosound);
    }

	init_scene();
	EnemyCount = EnemSpawnCount;
	TileAmount += EnemyCount;
	// Level One 
	while(1)
	{
		PlayerPosH += velocityY * PlayerSpeedMult;
		MoveEnem();
		move_sprite(PlayerTile, PlayerPosW, PlayerPosH);
		PlayerInput();
		Shoot();
		// Check Speed of Enemy
		SpeedUplvlone();
		Collection();
		CheckColl();
		// Print Scores
		gotoxy(1,1);
		printf("Score: %d", score);
		framecounter++;
		wait_vbl_done();
		}	
}




void init_scene(void)
{
	// Set Pallet 
	// 1. Paletten in den GBC-Speicher laden
	set_sprite_palette(0, 1, PlayerPalette); // Palette 0 setzen
	set_sprite_prop(PlayerTile, 0);          // nutzt Palette 0
	//Set Enmy Tiles 

	set_sprite_palette(2, 1, EnemyPalette);

	set_sprite_palette(1,1, ExplosionPalette);
	set_sprite_prop(ExplosionTile, 1);
	// Set BG Tile 
	set_bkg_palette(0, 1,Bkgpalette);
	

	// Set Sprite data 
	set_sprite_data(PlayerTile,1, player);	
	set_sprite_tile(PlayerTile, PlayerTile);
	set_sprite_data(BulletTile, 1, Bullet);
	set_sprite_tile(BulletTile, BulletTile);
	set_sprite_data(TestingTile, 1, Testing);	
	set_sprite_tile(TestingTile, TestingTile);
	set_sprite_data(InvinceTile, 1, Invince);
	set_sprite_tile(InvinceTile, InvinceTile);
	set_sprite_data(InvinceEffectTile, 1, InvinceFX);
	set_sprite_tile(InvinceEffectTile, InvinceEffectTile);
	set_sprite_data(BombTile, 1, bomb);	
	set_sprite_tile(BombTile, BombTile);
	set_sprite_data(ExplosionTile, 1, Explosion);	
	set_sprite_tile(ExplosionTile, ExplosionTile);
	
	move_sprite(ExplosionTile, 0,0);
	move_sprite(BulletTile, 0, 0);
	move_sprite(TestingTile , TestingPosW, TestingPosH);
	move_sprite(PlayerTile, PlayerPosW, PlayerPosH);
	// Set Data For 4 enemys 
	for(int i = TileLocation; i <= MaxEnemyCount; i++)
		{
		set_sprite_data(i, 1, Enemy);
		set_sprite_tile(i, i);
		set_sprite_prop(i, 2);
		}
		InvinceCDown = CollectCooldown;
		BombCDown = CollectCooldown % 2;
		GetSpawnInvince();
		GetSpawnBomb();
	}

void MoveEnem(void)
{
    for(int i = 0; i < EnemyCount; i++)
    {
        EnemPosW[i] -= EnemSpeed;
        move_sprite(TileLocation + i, EnemPosW[i], EnemPosH[i]);
    }
    GetSpawn();
}


void GetSpawn(void)
{
    for(int i = 0; i < EnemyCount; i++)
    {
        if (EnemPosW[i] <= 0)
        {
            EnemPosH[i] = (rand() % (MaxSpawnPosH - MinSpawnPosH + 1)) + MinSpawnPosH;
            EnemPosW[i] = (rand() % (MaxSpawnPosW - MinSpawnPosW + 1)) + MinSpawnPosW;
            move_sprite(TileLocation + i, EnemPosW[i], EnemPosH[i]);
        }
    }
}

void CheckColl(void)
{
    for(int i = 0; i < EnemyCount; i++)
    {
        // 1. Spieler vs. Gegner
        if (PlayerPosW < EnemPosW[i] + EnemSize &&
            PlayerPosW + PlayerSize > EnemPosW[i] &&
            PlayerPosH < EnemPosH[i] + EnemSize &&
            PlayerPosH + PlayerSize > EnemPosH[i] && CollectedInvince == false)
        {
        move_sprite(ExplosionTile, PlayerPosW, PlayerPosH);
        delay(200);
        move_sprite(ExplosionTile, 0,0);
        	play_death();
            while (GameOver() != 1)
            {
                EnemSpeed = 2;
                wait_vbl_done();
            }
            gotoxy(1, 1);
            printf("                 ");
            return; // Schleife nach Game Over sofort sauber verlassen
        }

        // 2. Bullet vs. Gegner
        if (BullActive == true &&
            BulletPosW < EnemPosW[i] + EnemSize &&
            BulletPosW + BulletSize > EnemPosW[i] &&
            BulletPosH < EnemPosH[i] + EnemSize &&
            BulletPosH + BulletSize > EnemPosH[i])
        {
			play_explosion();
            BullActive = false;
            BulletPosW = 0;
            move_sprite(BulletTile, 0, 0); // Bullet sofort vom Bildschirm nehmen
			move_sprite(ExplosionTile, EnemPosW[i], EnemPosH[i]);
			delay(60);
			move_sprite(ExplosionTile, 0,0);
            EnemPosH[i] = (rand() % (MaxSpawnPosH - MinSpawnPosH + 1)) + MinSpawnPosH;
            EnemPosW[i] = (rand() % (MaxSpawnPosW - MinSpawnPosW + 1)) + MinSpawnPosW;
            move_sprite(TileLocation + i, EnemPosW[i], EnemPosH[i]);
			
            score += scorecount;
            hitcounter++;
        }
        // If Collect Invince
        if (!CollectedInvince && PlayerPosW < InvincePosW + EnemSize &&
                    PlayerPosW + PlayerSize > InvincePosW &&
                    PlayerPosH < InvincePosH + EnemSize &&
                    PlayerPosH + PlayerSize > InvincePosH)
                    {
						GetSpawnInvince();
                    	move_sprite(InvinceTile , InvincePosW, InvincePosH);
						InvinceCDown = CollectCooldown;
						CollectedInvince = true;
						play_collect();
                    }
        if (!CollectedBomb && PlayerPosW < BombPosW + BombSize &&
                    PlayerPosW + PlayerSize > BombPosW &&
                    PlayerPosH < BombPosH + BombSize &&
                    PlayerPosH + PlayerSize > BombPosH)
                    {
						GetSpawnInvince();
                    	move_sprite(BombTile , BombPosW, BombPosH);
						BombCDown = CollectCooldown % 2;
						CollectedBomb = true;
						play_death();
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

if ((keys & J_B) &&(BullActive == false) && (CollectedBomb == false))
{
	BulletPosH = PlayerPosH;
	BulletPosW = PlayerPosW;
	BullActive = true;
	play_pew();
}
}


void Shoot(void)
{

	if(BullActive == true && CollectedBomb == false)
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


void clearscene(void)
{
    for(int i = 0; i < MaxEnemyCount; i++)
    {
        EnemPosH[i] = 0;
        EnemPosW[i] = 0;
        move_sprite(TileLocation + i, 0, 0);
    }
    BullActive = false;
    move_sprite(BulletTile, 0, 0);
    move_sprite(PlayerTile, 0, 0);
    move_sprite(InvinceTile, 0,0);
    move_sprite(InvinceEffectTile, 0,0);
    move_sprite(BombTile, 0,0);
}

void setscene(void)
{
	GetSpawn();
 	PlayerPosH = 60; 
 	PlayerPosW = 20;
 	GetSpawnInvince();
 	GetSpawnBomb();
}

int GameOver(void)
{
	int keys = joypad();
	clearscene();
	if(score >= hscore)
	{
		hscore = score;
	}
	score = 000;
	hitcounter = 0;
	EnemyCount = EnemSpawnCount;
	CollectedInvince = false;
	CollectedBomb = false;
	gotoxy(6,10);
	printf("Game Over\n Press A To Restart");
	gotoxy(6,9);
	printf("Best: %d", hscore);
		if(keys & J_A)
		{
			gotoxy(5,10);
			printf("          \n                   ");
			gotoxy(6,9);
			printf("            ");
			PlayerPosH = 60; 
			PlayerPosW = 20;
			GetSpawnInvince();
			move_sprite(InvinceTile,InvincePosW, InvincePosH);
			return 1;
		}
	return 0;
}


void SpeedUplvlone(void)
{
	int nextSpeed = 25;
		if(hitcounter >= nextSpeed)
		{
			EnemSpeed++;
			hitcounter = 0;
		}
}


void Collection(void)
{
BombCDown--;
InvinceCDown--;
//Run Invince Checks
if(CollectedInvince == true)
{
	InvinceCool--;
	gotoxy(1,2);
	printf("Inv:%d", InvinceCool);
	InvincePosW = PlayerPosW;
	InvincePosH = PlayerPosH;
	move_sprite(InvinceEffectTile,InvincePosW, InvincePosH);
}
if(InvinceCDown <= 0)
{	
	InvincePosW--;
	move_sprite(InvinceTile,InvincePosW, InvincePosH);
}
if(InvincePosW <= 0)
{
	InvinceCDown = CollectCooldown;
	GetSpawnInvince();
	move_sprite(InvinceTile,InvincePosW, InvincePosH);
}
if(InvinceCool <= 0 && CollectedInvince == true)
{
	CollectedInvince = false;
	InvinceCool = 300;
	InvinceCDown = CollectCooldown;
	GetSpawnInvince();
	move_sprite(InvinceTile,InvincePosW, InvincePosH);
	move_sprite(InvinceEffectTile,0, 0);	
	gotoxy(1,2);
	printf("         ");
}

// Run Bomb Checks 
if(CollectedBomb == true)
{
	BombCool--;
	gotoxy(1,2);
	printf("Bmb:%d",BombCool);
	BombPosW = 0;
	BombPosH = 0;
	move_sprite(BombTile,BombPosW, BombPosH);
}
if(BombCDown <= 0)
{	
	BombPosW--;
	move_sprite(BombTile,BombPosW, BombPosH);
}
if(BombPosW <= 0)
{
	BombCDown = CollectCooldown;
	GetSpawnBomb();
	move_sprite(BombTile,BombPosW, BombPosH);
}
if(BombCool <= 0 && CollectedBomb == true)
{
	CollectedBomb = false;
	BombCool = 300;
	BombCDown = CollectCooldown % 2;
	GetSpawnBomb();
	move_sprite(BombTile,BombPosW, BombPosH);
	gotoxy(1,2);
	printf("         ");
}
}

void GetSpawnInvince(void)
{
	InvincePosH = (rand() % (MaxSpawnPosH - MinSpawnPosH + 1)) + MinSpawnPosH;
	InvincePosW = (rand() % (MaxSpawnPosW - MinSpawnPosW + 1)) + MinSpawnPosW;
}

void GetSpawnBomb(void)
{
	BombPosH = (rand() % (MaxSpawnPosH - MinSpawnPosH + 1)) + MinSpawnPosH;
	BombPosW = (rand() % (MaxSpawnPosW - MinSpawnPosW + 1)) + MinSpawnPosW;
}



// SFX

void play_explosion(void) {
    NR41_REG = 0x3F; // Sound-Länge (0x00 bis 0x3F, irrelevant wenn Bit 6 in NR44 = 0)
    NR42_REG = 0x56; // Start-Lautstärke max (F), klingt langsam aus (7)
    NR43_REG = 0x32; // Rausch-Frequenz und Klangfarbe (tiefes Rauschen)
    NR44_REG = 0x80; // Bit 7 = 1 startet den Sound (Trigger), Bit 6 = 0 (spielt bis leise)
}

void play_pew(void) {
	NR10_REG = 0x3B;
 	NR11_REG = 0x80;
 	NR12_REG = 0xF4;
 	NR13_REG = 0x00;
 	NR14_REG = 0x87;
}


void play_death(void){
	NR10_REG = 0x1E;
	NR11_REG = 0x10;
	NR12_REG = 0xF3;
	NR13_REG = 0x00;
	NR14_REG = 0x87;
}

void play_collect(void)
{
	NR10_REG=0X3B;
	NR11_REG=0X80;
	NR12_REG=0XF3;
	NR13_REG=0X35;
	NR14_REG=0X87;
}
