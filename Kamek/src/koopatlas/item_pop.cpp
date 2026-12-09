#include "koopatlas/item_pop.h"



dWMPopItem_c::dWMPopItem_c() {
}



dActor_c* dWMPopItem_c::build() {
	void *buffer = AllocFromGameHeap1(sizeof(dWMPopItem_c));
	return new(buffer) dWMPopItem_c;
}


const char* PopUpItemANL [] = { "I_kinoko", NULL };


const SpriteData PopUpItemSpriteData = 
{ ProfileId::PopUpItem, 0, 0, 0, 0, 0x100, 0x100, 0, 0, 0, 0, 0 };

Profile PopUpItemProfile(&dWMPopItem_c::build, SpriteId::PopUpItem, &PopUpItemSpriteData, ProfileId::PopUpItem, ProfileId::PopUpItem, "PopUpItem", PopUpItemANL);



int dWMPopItem_c::onCreate() {
  

	return true;
}


int dWMPopItem_c::onDelete() {
	
	return true;
}


int dWMPopItem_c::onExecute() {

	

	return true;
}

int dWMPopItem_c::onDraw() {
	
	return true;
}


	




