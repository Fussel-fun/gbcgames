#include <gb/gb.h>
#include "ptileone.h"

int main ()
{
	DISPLAY_ON;
	SHOW_SPRITES;

	// Set Sprite data 
	set_sprite_data(0,1, player);

	// Move Sprite On Screen 
	movesprite(60, 60);

	wait_vbl_done();
	return 0;
}
