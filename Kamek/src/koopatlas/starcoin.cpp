#include "koopatlas/starcoin.h"
#include <game.h>


extern "C" void wide_itoa(int value, wchar_t *buffer, u32 bufferSize, int maxNumChars, int isFullWidth);






dWMStarCoin_c *dWMStarCoin_c::instance = 0;

dWMStarCoin_c *dWMStarCoin_c::build() {
	void *buffer = AllocFromGameHeap1(sizeof(dWMStarCoin_c));
	dWMStarCoin_c *c = new(buffer) dWMStarCoin_c;

	instance = c;
	return c;
}

dWMStarCoin_c::dWMStarCoin_c() : state(this) {
	layoutLoaded = false;
	visible = false;
	state.setState(&StateID_Hidden);
}

CREATE_STATE(dWMStarCoin_c, Hidden);
CREATE_STATE(dWMStarCoin_c, ShowWait);
CREATE_STATE(dWMStarCoin_c, ShowSectionWait);
CREATE_STATE(dWMStarCoin_c, Wait);
CREATE_STATE(dWMStarCoin_c, HideSectionWait);
CREATE_STATE(dWMStarCoin_c, HideWait);

int dWMStarCoin_c::onCreate() {

	CHECKP_NO_POWER = false;

	HARD_MODE = false;

	different_settings_count=2;

	if (!layoutLoaded) {
		bool gotFile = layout.loadArc("StarCoins.arc", false);
		if (!gotFile)
			return false;

		bool output = layout.build("StarCoins.brlyt");

		layout.layout.rootPane->trans.x = -112.0f;
		if (IsWideScreen()) {
			layout.layout.rootPane->scale.x = 0.735f;
		} else {
			layout.clippingEnabled = true;
			layout.clipX = 0;
			layout.clipY = 52;
			layout.clipWidth = 640;
			layout.clipHeight = 352;
			layout.layout.rootPane->scale.x = 0.731f;
			layout.layout.rootPane->scale.y = 0.7711f;
		}

		//static const char *brlanNames[] = {
		//	"StarCoins_Show.brlan",
		//	"StarCoins_ShowSection.brlan",
		//	"StarCoins_HideSection.brlan",
		//	"StarCoins_ShowArrow.brlan",
		//	"StarCoins_HideArrow.brlan",
		//};
		static const char *groupNames[] = {
			"base", "section", "section", "leftArrow", "leftArrow", "rightArrow", "rightArrow"
		};

		//layout.loadAnimations(brlanNames, 5);
		layout.loadGroups(groupNames, (int[7]){0, 1, 2, 3, 4, 3, 4}, 7);
		//layout.disableAllAnimations();

		layout.drawOrder = 1;

	//for (int col = 0; col < COLUMN_COUNT; col++) {
	//	for (int shine = 0; shine < SHINE_COUNT; shine++) {
	//		char name[8];
	//		sprintf(name, "Shine%d%d", col, shine);
	//		Shine[col][shine] = layout.findPictureByName(name);
	//	}

	//	for (int row = 0; row < ROW_COUNT; row++) {
	//		char lname[12];
	//		sprintf(lname, "LevelName%d%d", col, row);
	//		LevelName[col][row] = layout.findTextBoxByName(lname);

	//		char coname[16], cname[8];
	//		for (int i = 0; i < 3; i++) {
	//			sprintf(coname, "CoinOutline%d%d%d", col, row, i);
	//			CoinOutline[col][row][i] = layout.findPictureByName(coname);

	//			sprintf(cname, "Coin%d%d%d", col, row, i);
	//			Coin[col][row][i] = layout.findPictureByName(cname);
	//		}
	//	}
	//}

		static const char *tbNames[] = {
			"LeftTitle", "RightTitle", "BtnBackText",
		};
		layout.getTextBoxes(tbNames, &LeftTitle, 3);

		static const char *picNames[] = {
			"DPadLeft", "DPadRight",
		};
		layout.getPictures(picNames, &DPadLeft, 2);

		DPadLeft->SetVisible(false);
		DPadRight->SetVisible(false);

		layoutLoaded = true;
	}

	return true;
}


int dWMStarCoin_c::onDelete() {
	return layout.free();
}


void dWMStarCoin_c::show() {
	if (state.getCurrentState() == &StateID_Hidden)
		state.setState(&StateID_ShowWait);
}


int dWMStarCoin_c::onExecute() {
	state.execute();

	if (visible) {
		//layout.execAnimations();
		layout.update();
	}

	return true;
}

int dWMStarCoin_c::onDraw() {
	if (visible)
		layout.scheduleForDrawing();

	return true;
}


void dWMStarCoin_c::showLeftArrow() {
	if (!isLeftArrowVisible) {
		isLeftArrowVisible = true;
	//	layout.enableNonLoopAnim(SHOW_LEFT_ARROW);
		DPadLeft->SetVisible(true);
	}
}

void dWMStarCoin_c::showRightArrow() {
	if (!isRightArrowVisible) {
		isRightArrowVisible = true;
	//	layout.enableNonLoopAnim(SHOW_RIGHT_ARROW);
		DPadRight->SetVisible(true);
	}
}

void dWMStarCoin_c::hideLeftArrow() {
	if (isLeftArrowVisible) {
		isLeftArrowVisible = false;
	//	layout.enableNonLoopAnim(HIDE_LEFT_ARROW);
		DPadLeft->SetVisible(false);
	}
}

void dWMStarCoin_c::hideRightArrow() {
	if (isRightArrowVisible) {
		isRightArrowVisible = false;
	//	layout.enableNonLoopAnim(HIDE_RIGHT_ARROW);
		DPadRight->SetVisible(false);
	}
}

void dWMStarCoin_c::setLeftArrowVisible(bool value) {
	if (value)
		showLeftArrow();
	else
		hideLeftArrow();
}

void dWMStarCoin_c::setRightArrowVisible(bool value) {
	if (value)
		showRightArrow();
	else
		hideRightArrow();
}


bool dWMStarCoin_c::canScrollLeft() const {
	return (currentSectionIndex > 0);
}
bool dWMStarCoin_c::canScrollRight() const {
	return (currentSectionIndex < (availableSectionCount - 1));
}

void dWMStarCoin_c::loadInfo() {
	WriteBMGToTextBox(BtnBackText, GetBMG(), 3, 1, 0);

	

	currentSection = 1;
	currentSectionIndex = 1;
	availableSectionCount = different_settings_count;

	// figure out which sections should be available
	
	// if we didn't find the wanted one, use the first one available
	
}

void dWMStarCoin_c::loadSectionInfo() {
	

	// get everything we'll need
	//SaveBlock *save = GetSaveFile()->GetBlock(-1);
	//dLevelInfo_c *linfo = &dLevelInfo_c::s_info;
//
	//dLevelInfo_c::entry_s *names[COLUMN_COUNT];
	//for (int i = 0; i < COLUMN_COUNT; i++)
	//	names[i] = linfo->searchByDisplayNum(currentSection, 100+i);
//
	//bool useSubworlds = (COLUMN_COUNT > 1) && names[1];
//
	//int currentPosition[COLUMN_COUNT];
	//int currentColumn = 0; // only incremented in single-subworld mode
//
	//for (int i = 0; i < COLUMN_COUNT; i++)
	//	currentPosition[i] = 0;
//
	//dLevelInfo_c::section_s *section = linfo->getSectionByIndex(currentSection);
//
	//int earnedCoins = 0, earnableCoins = 0;
	//// earnedCoins is calculated later
//
	//for (int i = 0; i < section->levelCount; i++) {
	//	dLevelInfo_c::entry_s *level = &section->levels[i];
//
	//	// only pay attention to real levels
	//	if (!(level->flags & 2))
	//		continue;
//
	//	earnableCoins += 3;
//
	//	// is this level unlocked?
	//	u32 conds = save->GetLevelCondition(level->worldSlot, level->levelSlot);
//
	//	if (!(conds & COND_UNLOCKED))
	//		continue;
//
	//	// well, let's give it a slot
	//	if (useSubworlds) {
	//		currentColumn = (level->flags & 0x400) ? 1 : 0;
	//	} else {
	//		if (currentPosition[currentColumn] >= ROW_COUNT)
	//			currentColumn++;
	//	}
//
	//	visibleLevels[currentColumn][currentPosition[currentColumn]++] = level;
	//}

	// if the first column is empty, then move the second one over
//f (currentPosition[0] == 0 && useSubworlds) {
//	for (int i = 0; i < currentPosition[1]; i++) {
//		visibleLevels[0][i] = visibleLevels[1][i];
//		visibleLevels[1][i] = 0;
//	}
//
//	names[0] = names[1];
//	names[1] = 0;
//

	// if the second column is empty, remove its name
//if (currentPosition[1] == 0 && useSubworlds)
//	names[1] = 0;

	// work out the names





	if (currentSection == 1){
		WriteAsciiToTextBox(LeftTitle, "Hard Mode: ");

	} else if (currentSection == 2){
		WriteAsciiToTextBox(LeftTitle, "Collision Debug: ");

	}


	

	


	if (currentSection == 1){
		if (HARD_MODE == true){
			WriteAsciiToTextBox(RightTitle, "Enabled");
		}else{
			WriteAsciiToTextBox(RightTitle, "Disabled");
		}


		
	} else if (currentSection == 2){

		if (CHECKP_NO_POWER == true){
			WriteAsciiToTextBox(RightTitle, "Enabled");
		}else{
			WriteAsciiToTextBox(RightTitle, "Disabled");
		}
		
	}


	LeftTitle->SetVisible(true);
	RightTitle->SetVisible(true);

	
}


void dWMStarCoin_c::beginState_Hidden() { }
void dWMStarCoin_c::executeState_Hidden() { }
void dWMStarCoin_c::endState_Hidden() { }

static const int secretCode[] = {
	WPAD_UP,WPAD_UP,WPAD_DOWN,WPAD_DOWN,
	WPAD_LEFT,WPAD_RIGHT,WPAD_LEFT,WPAD_RIGHT,
	WPAD_ONE,WPAD_TWO,0
};
static const int secretCodeButtons = WPAD_UP|WPAD_DOWN|WPAD_LEFT|WPAD_RIGHT|WPAD_ONE|WPAD_TWO;
static int secretCodeIndex = 0;
static int minusCount = 0;
extern bool enableHardMode;
extern bool enableDebugMode;
extern u8 isReplayEnabled;

void dWMStarCoin_c::beginState_ShowWait() {
	visible = true;
	loadInfo();
	//layout.enableNonLoopAnim(SHOW_ALL);

	secretCodeIndex = 0;
	minusCount = 0;
}
void dWMStarCoin_c::executeState_ShowWait() {
	//if (!layout.isAnimOn(SHOW_ALL))
	state.setState(&StateID_ShowSectionWait);
}
void dWMStarCoin_c::endState_ShowWait() { }

void dWMStarCoin_c::beginState_ShowSectionWait() {
	loadSectionInfo();
	//layout.enableNonLoopAnim(SHOW_SECTION);

	if (currentSection==2)
		showLeftArrow();
	if (currentSection==1)
		showRightArrow();
}
void dWMStarCoin_c::executeState_ShowSectionWait() {
	
	
	state.setState(&StateID_Wait);
}
void dWMStarCoin_c::endState_ShowSectionWait() { }

void dWMStarCoin_c::showSecretMessage(const wchar_t *title, const wchar_t **body, int lineCount, const wchar_t **body2, int lineCount2) {
	
}

void dWMStarCoin_c::beginState_Wait() { }
void dWMStarCoin_c::executeState_Wait() {


	if (currentSection == 1){
		WriteAsciiToTextBox(LeftTitle, "Hard Mode: ");

	} else if (currentSection == 2){
		WriteAsciiToTextBox(LeftTitle, "Collision Debug: ");

	}

	if (currentSection == 1){
		if (HARD_MODE == true){
			WriteAsciiToTextBox(RightTitle, "Enabled");
		}else{
			WriteAsciiToTextBox(RightTitle, "Disabled");
		}


		
	} else if (currentSection == 2){

		if (CHECKP_NO_POWER == true){
			WriteAsciiToTextBox(RightTitle, "Enabled");
		}else{
			WriteAsciiToTextBox(RightTitle, "Disabled");
		}
		
	}


	int nowPressed = Remocon_GetPressed(GetActiveRemocon());



	if (nowPressed & WPAD_TWO){
		if (currentSection == 1){
			if (!enableHardMode) {
				enableHardMode = true;

				HARD_MODE = true;

				OSReport("Hard Mode enabled!\n");
				MapSoundPlayer(SoundRelatedClass, SE_VOC_MA_CS_COURSE_IN_HARD, 1);
				//showSecretMessage(L"Hard Mode", linesOn, lineCountOn);
			} else {
				HARD_MODE = false;
				enableHardMode = false;
				OSReport("Hard Mode disabled!\n");
				//showSecretMessage(L"Classic Mario", linesOff, lineCountOff);
			}

			//return;
		} else if (currentSection == 2){
			if (!enableDebugMode){
				enableDebugMode = true;
				CHECKP_NO_POWER = true;

				MapSoundPlayer(SoundRelatedClass, SE_VOC_MA_GET_PRIZE, 1);
			} else {
				enableDebugMode = false;
				CHECKP_NO_POWER = false;
				
				//showSecretMessage(L"Classic Mario", linesOff, lineCountOff);
			}

			


			//return;
		}
	}



	if (nowPressed & WPAD_ONE) {
		MapSoundPlayer(SoundRelatedClass, SE_SYS_DIALOGUE_OUT_AUTO, 1);
		willExit = true;
		state.setState(&StateID_HideSectionWait);


	} else if ((nowPressed & WPAD_LEFT) && currentSection == 2) {
		currentSection = 1;
		willExit = false;
		state.setState(&StateID_HideSectionWait);
	} else if ((nowPressed & WPAD_RIGHT) && currentSection == 1) {
		currentSection = 2;
		willExit = false;
		state.setState(&StateID_HideSectionWait);
	}
}
void dWMStarCoin_c::endState_Wait() { }

void dWMStarCoin_c::beginState_HideSectionWait() {
	//layout.enableNonLoopAnim(HIDE_SECTION);
	if (willExit) {
		hideLeftArrow();
		hideRightArrow();
	} else {

		if (currentSection==2)
			showLeftArrow();
		if (currentSection==1)
			showRightArrow();
	}
}
void dWMStarCoin_c::executeState_HideSectionWait() {
	
	if (willExit)
		state.setState(&StateID_HideWait);
	else
		state.setState(&StateID_ShowSectionWait);
	
}
void dWMStarCoin_c::endState_HideSectionWait() { }

void dWMStarCoin_c::beginState_HideWait() {
	//layout.enableNonLoopAnim(SHOW_ALL, true);
	//layout.grpHandlers[SHOW_ALL].frameCtrl.flags = 3; // NO_LOOP | REVERSE
}
void dWMStarCoin_c::executeState_HideWait() {
	
	state.setState(&StateID_Hidden);
}
void dWMStarCoin_c::endState_HideWait() {
	visible = false;
}

