#include <stdio.h>
#include <gb/gb.h>
#include <gbdk/console.h>
#include "Tiles/cact.h"

// Define Sprites 
unsigned char player[] = 
{
  0x1C,0x1C,0x3E,0x22,0x77,0x49,0x7F,0x41,
  0x77,0x49,0xF9,0x87,0xFE,0x82,0x7C,0x7C
};

unsigned char cact[] =
{
  0x00,0x00,0x18,0x18,0x99,0x99,0x5A,0x5A,
  0x3C,0x3C,0x18,0x18,0x18,0x18,0x18,0x18
};

// Define Var For Input 
uint8_t joypadCurrent=0,joypadPrevious=0;

// Define Var For Catc Movement
int cactPosHi = 90;
int cactPosLen = 160;
int cactPosReset =160;
int cactVramPos = 1;
 
// Define Var For Player Movement
int playerPosHi = 90;
int playerPosLen = 20;
int playerposBottom =90;
int playerVramPos = 0;
int fallspeed = 1;
int upspeed = -2;
int playerMaxHi = 72;
int velocityUp;
int velocityDown;

// Cooldowns
#define JUMP_COOLDOWN 10
#define FLOAT_COOLDOWN 20
void main(void)
{
// Setup Tiles And Screen 

SHOW_SPRITES;
DISPLAY_ON;
// Pass SpriteData To Vram 
set_sprite_data(playerVramPos, 1, player);
set_sprite_data(cactVramPos, 1, cact);
// Set Tiles 
set_sprite_tile(playerVramPos, playerVramPos);
set_sprite_tile(cactVramPos, cactVramPos);
// move Sprites On Screen 
move_sprite(playerVramPos, playerPosLen, playerPosHi);
move_sprite(cactVramPos, cactPosLen, cactPosHi);
// Start Cooldown 
	uint8_t cooldwn = 0;
	
// Set Default Velocity 
	velocityUp = 0;
	velocityDown = 0;
	
//Enter GameLoop 
while(1)
{
	// Check If Cooldwn Should Be running 
	

	// Move Cact From Left To right 
	move_sprite(cactVramPos, cactPosLen, cactPosHi);
	cactPosLen-=2;
	// If Catc is Behind screen Boarder Reset 
	if(cactPosLen <= -8)
	{
		cactPosLen = cactPosReset;
	}

	// Check For Player Colision
	if(playerPosLen < cactPosLen + 6 &&
	    playerPosLen + 6 > cactPosLen &&
	    playerPosHi < cactPosHi + 6 &&
	    playerPosHi + 6 > cactPosHi)
	{
		cactPosLen = cactPosReset;
		move_sprite(cactVramPos, cactPosLen, cactPosHi);
		gotoxy(5,5);
		printf("Game Over");
		delay(3000);
	    cls();
	}
	

	joypadPrevious=joypadCurrent;
	joypadCurrent = joypad();
	// Check for input 
	if((joypadCurrent & J_UP) && playerPosHi >= playerMaxHi)
	{
			velocityUp = upspeed;	
			playerPosHi += velocityUp;		
	}
	else if (playerPosHi != playerposBottom){
		velocityDown = fallspeed;
		velocityUp = 0;
		playerPosHi += velocityDown;
	}

	if(playerPosHi <= playerposBottom)
	{
		velocityDown = 0; 

	}

	


		move_sprite(playerVramPos, playerPosLen, playerPosHi);
		vsync();
	wait_vbl_done();
}


}
