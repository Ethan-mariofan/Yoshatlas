#ifndef __KOOPATLAS_ITEMPOP_H
#define __KOOPATLAS_ITEMPOP_H



#include <game.h>
#include <g3dhax.h>

class dWMPopItem_c : public dActor_c {
	public:
		static dActor_c* build();
		static dWMPopItem_c *instance;

		dWMPopItem_c();

		int onCreate();
		int onDelete();
		int onExecute();
		int onDraw();
		
};


 
#endif 