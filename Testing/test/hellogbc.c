#include <gb/gb.h>
#include <stdio.h>
#include <stdlib.h>

void movesprite(INT8 pox, INT8 poy);

unsigned char gohst[] =
{
  0x03,0x03,0x04,0x04,0x08,0x08,0x10,0x11,
  0x10,0x10,0x24,0x24,0x22,0x22,0x41,0x41,
  0x40,0x40,0x40,0x40,0x80,0x80,0x90,0x90,
  0x8F,0x8F,0x80,0x80,0x78,0x78,0x07,0x07,
  0xF0,0xF0,0x08,0x08,0x04,0x8C,0x8A,0x56,
  0x02,0x8A,0x01,0x01,0x01,0x89,0x01,0x71,
  0x81,0x81,0x81,0x81,0x81,0x81,0x82,0x82,
  0x02,0x02,0x04,0x04,0x18,0x18,0xE0,0xE0
 };


int posX = 8; // Horizontal
int posY = 64; // Vertical

int8_t velocityX = 0;
int8_t velocityY = 0; 

uint8_t joypadCurrent=0,joypadPrev=0;

void main(void)
{
set_sprite_data(0, 4, gohst);
 // Set the sprite's tile to what's in GB VRAM
movesprite(posX, posY);
while(1)
{
if(joypad() & J_RIGHT && posX <= 153)
{
	velocityX = 1;
}
else if(joypad() & J_LEFT && posX >= 8)
{
	velocityX = -1;
}
else if(joypad() & J_UP && posY >= 16)
{
	velocityY = -1;
}
else if(joypad() & J_DOWN && posY <= 144)
{
	velocityY = 1;
}
else if(posY <= 144)
{
	velocityY = 2;
}
else
{
	velocityY = 0;
	velocityX = 0;
}
movesprite(posX+=velocityX, posY);
movesprite(posX, posY+=velocityY);
wait_vbl_done();

	SHOW_SPRITES;
	DISPLAY_ON;	
}

}

void movesprite(INT8 pox, INT8 poy)
{
INT8 moveOneTile = 8;
INT8 Sprite = 4;
for(INT8 spriteCount = 0; spriteCount < Sprite; spriteCount++ )
{
	set_sprite_tile(spriteCount, spriteCount);
	if(spriteCount == 0)
	{
		move_sprite(spriteCount , pox, poy);
	}
	else if(spriteCount == 1)
	{
		move_sprite(spriteCount , pox, poy + moveOneTile);
	}
	else if(spriteCount == 2)
	{
		move_sprite(spriteCount , pox + moveOneTile, poy);
	}
	else if(spriteCount == 3)
	{
		move_sprite(spriteCount , pox + moveOneTile, poy + moveOneTile);
	}
}	
}

