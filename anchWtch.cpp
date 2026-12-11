
#include <anchWtch.h>
#include <navOS.h>
#include <navigation.h>
#include <debug.h>

#define ANCHOR_X	60
#define ANCHOR_Y	26


#define FIELD_W			55
#define FIELD_H			28

#define DIAGRAM_X			50
#define DIAGRAM_Y			137
#define DIAGRAM_W			222 
#define DIAGRAM_H			172
#define DIAGRAM_NAME		"anchDia.bmp"

#define DEPTH_X			38
#define DEPTH_Y			320
#define DEPTH_LBL			"Depth Fm"
#define DEPTH_MSG			"Depth as read from the depth sounder."

#define SCOPE_X			136
#define SCOPE_Y			80
#define SCOPE_LBL			"Scope x"
#define SCOPE_MSG			"Scope from your settings. 1:X where this is the X value."

#define CALC_RAD_X		136
#define CALC_RAD_Y		130
#define CALC_RAD_LBL		"Radius Ft"
#define CALC_RAD_MSG		"Calculated swing radius in feet."

#define CALC_RODE_X		160
#define CALC_RODE_Y		240
#define CALC_ROAD_LBL	"Rode Fm"
#define CALC_ROAD_MSG	"Calculated amount of rode in fathoms."

#define MARGIN_X			242
#define MARGIN_Y			130
#define MARGIN_LBL		"Margin Ft"
#define MARGIN_MSG		"Added distance in feet to add to the swing radius."

#define CALC_TOTAL_X		160
#define CALC_TOTAL_Y		320
#define CALC_TOTAL_LBL	"Swing Ft"
#define CALC_TOTAL_MSG	"Calcualted total swing radius including your margin value in feet."

#define SET_LOC_X			37
#define SET_LOC_Y			105

#define START_WCH_X		130
#define START_WCH_Y		378

#define LOC_BTN_X			51
#define LOC_BTN_Y			123
#define LOC_BTN			"mrkBt32.bmp"

#define NO_MARK_MSG		"Select a navigation mark first."
#define LOC_BTN_MSG		"Choose whether to use current location. Or current navigation mark."


#define WATCH_BTN_X		130
#define WATCH_BTN_Y		395
#define WATCH_BTN			"hook60b.bmp"

#define CALC_COLOR		LC_GREEN
#define SENS_COLOR		LC_BLUE
#define WAYPOINT_COLOR	LC_RED
#define PARAM_COLOR		LC_PINK
#define USER_COLOR		LC_WHITE

#define RESET_X			ERECT_X + ERECT_W + 20
#define RESET_Y			ERECT_Y - 8



// ***************************************************************************************
// watchFieldAddOn - The bits that control source and colors for sourced data items. 
// ***************************************************************************************

				
watchFieldAddOn::watchFieldAddOn(void) {

	ourParamType	= noParam;
	ourSource		= setByUser;
	ourFrame			= NULL;
}


watchFieldAddOn::~watchFieldAddOn(void) { }

	
// We're going to use the frame color to show the source of this value. So we need a link
// to our frame.
void watchFieldAddOn::setFrame(rectObj* inFrame) { ourFrame = inFrame; }


// We get our type of info. set here. Rode, depth etc.
void watchFieldAddOn::setType(paramType inParam) { ourParamType = inParam; }


// If someone wants to know what we are. They ask here.
paramType watchFieldAddOn::getType(void) { return ourParamType; }


// Given what kind of info. we are holding. Is this a valid source for it?
bool watchFieldAddOn::checkSource(paramSource inSource) {

	bool	result;
	
	result = false;
	switch(ourParamType) {
		case noParam		: break;
		case depthParam	:
				result = (inSource==sensors||inSource==setByUser);
		break;		
		case scopeParam	:
			result = (inSource==settings||inSource==setByUser);
		break;
		case rodeParam		:
			result = (inSource==calcualated||inSource==waypoint||inSource==setByUser);
		break;
		case radiusParam	:
			result = (inSource==calcualated||inSource==setByUser);
		break;
		case marginParam	:
			result = (inSource==settings||inSource==setByUser);
		break;
		case swingParam	:
			result = (inSource==calcualated||inSource==setByUser);
		break;
		case locParam	:
			result = (inSource==sensors||inSource==waypoint);
		break;
	}
	return result;
}


// Set the source we'll use to set our value. If applicable to our info. type.
void watchFieldAddOn::setSource(paramSource inSource) {

	if (checkSource(inSource) && ourFrame) {
		ourSource = inSource;
		switch(ourSource) {
			case settings		: ourFrame->setColor(PARAM_COLOR);		break;
			case sensors		: ourFrame->setColor(SENS_COLOR);		break;
			case calcualated	: ourFrame->setColor(CALC_COLOR);		break;
			case setByUser		: ourFrame->setColor(USER_COLOR);		break;
			case waypoint		: ourFrame->setColor(WAYPOINT_COLOR);	break;
		}
	}	
}


// Want to know our source? Just ask.
paramSource watchFieldAddOn::getSource(void) { return ourSource; }



// ***************************************************************************************
// locChoiceDbox - Holds the button that swaps the boolean of the choice.
// ***************************************************************************************

#define LOCCHD_X_TWEAK 20
#define LOCCHD_Y_TWEAK 40


locChoiceDbox::locChoiceDbox(const char* msg,listener* inListener)
	: alertObj(msg,inListener,choiceAlert,true,true) {
	
	markMsg = NULL;																		// Let's do this first. So we don't forget.
	
	x = x - LOCCHD_X_TWEAK;																// We start by moving the alert box a bit.
	y = y + LOCCHD_Y_TWEAK;																// In the y direction as well.
	width = width + LOCCHD_X_TWEAK * 2;												// Take care of growing the width.
	height = height + LOCCHD_Y_TWEAK;												// And height.
	cancelBtn->x = cancelBtn->x + LOCCHD_X_TWEAK;								// Now we move the buttons over.
	cancelBtn->y = cancelBtn->y + LOCCHD_Y_TWEAK;								// And down.
	okBtn->x = okBtn->x + LOCCHD_X_TWEAK;											// Ok button gets same  treatment.
	okBtn->y = okBtn->y + LOCCHD_Y_TWEAK;											// Slide it down.
	theMsg->width = theMsg->width + LOCCHD_X_TWEAK * 2;						// Now make the message rectangle wider.
	theMsg->height = theMsg->height + LOCCHD_Y_TWEAK;							// Taller too.
	theMsg->calculate();																	// Repaginate the text for the bigger box.
	
	stdComBtn*	sortBtn = newStdBtn(10,okBtn->y,icon32,sortCmd,this);		// Create a standard button..
	if (sortBtn) {																			// Got the button?
		addObj(sortBtn);																	// Stick it to us.
	}
	useMark = false;																		// Thinking most will want to just drop it here.
	markMsgLbl = new label(sortBtn->x+40,sortBtn->y+10,85,8);				// Whip up a label for the message.
	if (markMsgLbl) {																		// If we got one..																
		setMsg();																			// Set the message.
		addObj(markMsgLbl);																// Add it to ourselves.
	}																						
}


locChoiceDbox::~locChoiceDbox(void) { freeStr(&markMsg); }

	
void locChoiceDbox::setMsg(void) {

	if (markMsgLbl) {
		if (useMark) {
			heapStr(&markMsg,"Nav mark.");
		} else {
			heapStr(&markMsg,"Current loc. ");
		}
		markMsgLbl->setValue(markMsg);
	}
}
	
			
void locChoiceDbox::changeChoice(void) {

	useMark = !useMark;
	setMsg();
}


bool locChoiceDbox::getChoice(void) { return useMark; }


void locChoiceDbox::handleCom(stdComs comID) {

	if (comID==sortCmd) {
		changeChoice();
	} else {
		alertObj::handleCom(comID);
	}
}


// ***************************************************************************************
// setLocationBtn - Click to set location choice from main screen.
// ***************************************************************************************


setLocationBtn::setLocationBtn(int xLoc,int yLoc,const char* path)
	: iconButton(xLoc,yLoc,path,32),listener(),watchFieldAddOn() {
	
	ourDbox	= NULL;
	ourAlert	= NULL;
	useMark	= false;
}
	
	
setLocationBtn::~setLocationBtn(void) {  }
	
	
void setLocationBtn::doAction(void) {
 
  	savedEventSet = ourPanel->getEventSet();				// Shut down the panel's events.
 	if (ourNavigator->haveMark()) {							// We have a mark?
		ourDbox = new locChoiceDbox(LOC_BTN_MSG,this);	// Fire up our dBox.
	} else {															// Else, none selected.
		ourAlert = new alertObj(NO_MARK_MSG,this,noteAlert);
	}
}


void setLocationBtn::handleCom(stdComs comID) {

	if (ourAlert) {
		ourAlert = NULL;
	} else if (ourDbox) {
		switch(comID) {
			case okCmd	:
				useMark = ourDbox->getChoice();
				if (useMark) {
					setSource(waypoint);
				} else {
					setSource(sensors);
				}
				((anchWtch*)(ourPanel))->calculateItems();
				ourDbox = NULL;
			break;
			case cancelCmd	:
				ourDbox = NULL;
			break;
		}
		ourPanel->setEventSet(savedEventSet);
	}
}


	
// ***************************************************************************************
// setWatchBtn - Packes up the bits and fires off the anchor watch from the navigator.
// ***************************************************************************************


setWatchBtn::setWatchBtn(int xLoc,int yLoc,const char* path)
	: iconButton(xLoc,yLoc,path,60),watchFieldAddOn() {  
	
	
}
	
	
setWatchBtn::~setWatchBtn(void) {  }


void setWatchBtn::doAction(void) {

	globalPos	anchorPos;
	double		radius;
	
	if (((anchWtch*)ourPanel)->locationBtn->useMark) {						// We using our current nav mark?
		ourNavigator->getMark(&anchorPos);										// Grab it and copy to local position.
	} else {																				// Else, we're using current posotion
		anchorPos = ourNavigator->getFix();										// Grab thata and copy to local.
	}																						//
	radius = ((anchWtch*)ourPanel)->totalRadiusFld->getNumValue();		// Grab our resultant radius.
	ourNavigator->setAnchorWatch(&anchorPos,radius);						// Stuff 'em all in and start the anchor watch.
	nextPanel = HOME_PANEL_ID;														// return to the home panel. Now in anchor mode.
}




// ***************************************************************************************
// watchField - Base for the fields that hold values and can be overridden.
// ***************************************************************************************


watchField::watchField(rect* inRect,valueType inType,const char* inMsg)
	: valueField(inRect,inType,inMsg) {
	
	ourSource	= setByUser;	// Well, we need something in here.
}
	
	
watchField::~watchField(void) {  }


// Create and fire off the editing modal.	
void watchField::doAction(void) {

	savedEventSet = ourPanel->getEventSet();						// Shut down the panel's events.
	ourDbox = new watchEditDbox(this,ourMsg,sType320x480);	// Fire up the dialog box.
}


// We are asked to update a field. First we ask the dialog box if this is a reset. If so,
// we reset the field to it's original source. Otherwise, we set the field to the typed in
// new value, and the source to setByUser.
void watchField::updateValue(const char* newValue) {
		
	if (((watchEditDbox*)ourDbox)->getReset()) {						// If this is a reset..
		switch(ourParamType) {												// If our type is..
			case depthParam	: setSource(sensors);		break;	// depth, it's sensors.
			case scopeParam	: setSource(calcualated);	break;	// scope is calculated..
			case rodeParam		: setSource(calcualated);	break;	// You get the picture..
			case radiusParam	: setSource(calcualated);	break;	//
			case marginParam	: setSource(settings);		break;	//
			case swingParam	: setSource(calcualated);	break;	//
			case noParam		: return;									// No param? Just give up. They done gone mad.
		}																			//
	} else {																		//
		valueField::updateValue(newValue);								// Jam in the new value.
		setSource(setByUser);												// Tell the world it's an override.
	}																				//
	((anchWtch*)ourPanel)->calculateItems();							// Do the calculation stuff.
}



// ***************************************************************************************
// watchEditDbox - The dialog box that one sets or clears field defaults with.
// ***************************************************************************************


watchEditDbox::watchEditDbox(watchField* inField,const char* alertMsg,screenTypes inType)
	: valueEditDbox(inField,alertMsg,inType) {
	
	stdComBtn*	resetBtn;
	
	resetVal = false;	
	resetBtn = newStdBtn(RESET_X,RESET_Y,icon32,resetCmd,this);	// Grab a reset button.
	if (resetBtn) {
		addObj(resetBtn);
	}
}


watchEditDbox::~watchEditDbox(void) {  }


void 	watchEditDbox::handleCom(stdComs comID) {

	if (comID==resetCmd) {
		resetVal = true;
	}
	valueEditDbox::handleCom(comID);
}


void 	watchEditDbox::doReset(void) { resetVal = !resetVal; }


bool 	watchEditDbox::getReset(void) { return resetVal; }		



// ***************************************************************************************
// anchWtch - Our main panel that holds it all.
// ***************************************************************************************


anchWtch::anchWtch(int newAppID)
	: panel(newAppID) {  }


anchWtch::~anchWtch(void) {  }


watchField* anchWtch::setupField(int inX,int inY,const char* labelTxt,const char* inMsg) {
	
	rect			frame(inX,inY,FIELD_W,FIELD_H);
	rectObj*		ourRectObj;
	watchField*	valueLbl;
	label*		itemlabel;
	
	ourRectObj = new rectObj(&frame);
	if (ourRectObj) {
		ourRectObj->setColor(&darkYellow);
		addObj(ourRectObj);
		itemlabel = new label(inX,inY+FIELD_H+2,FIELD_W,8);
		if (itemlabel) {
			itemlabel->setColors(&darkYellow);
			itemlabel->setValue(labelTxt);
			addObj(itemlabel);
			frame.insetRect(3);
			frame.moveRect(0,2);
			valueLbl = new watchField(&frame,aNumber,inMsg);
			if (valueLbl) {
				ourTxtPallette.setTypeFace(valueLbl,smallValues);
				valueLbl->setFrame(ourRectObj);
				valueLbl->setEventSet(fullClick);
				addObj(valueLbl);
				return valueLbl;
			}
		}
	}
	return NULL;
}
	
		
void anchWtch::setup(void) {
	
	rect			frame;
	fontLabel*	aLbl;
	label*		itemlabel;
	
	frame.setRect(ANCHOR_X,ANCHOR_Y,200,30);
	aLbl = new fontLabel(&frame);
	ourTxtPallette.setTypeFace(aLbl,panelTitle);
	aLbl->setValue("Anchor setup");
	addObj(aLbl);
	
	frame.setRect(DIAGRAM_X,DIAGRAM_Y,DIAGRAM_W,DIAGRAM_H);
	setFilePath(DIAGRAM_NAME);
	bmpObj* theDiagram = new bmpObj(&frame,mFilePath);
	if (theDiagram) {
		addObj(theDiagram);
	}
				
	depthFld = setupField(DEPTH_X,DEPTH_Y,DEPTH_LBL,DEPTH_MSG);
	if (depthFld) {
		depthFld->setType(depthParam);
		depthFld->setSource(sensors);
	}

	scopeFld = setupField(SCOPE_X,SCOPE_Y,SCOPE_LBL,SCOPE_MSG);
	if (scopeFld) {
		scopeFld->setType(scopeParam);
		scopeFld->setSource(settings);
	}
	
	rodeFld = setupField(CALC_RODE_X,CALC_RODE_Y,CALC_ROAD_LBL,CALC_ROAD_MSG);
	if (rodeFld) {
		rodeFld->setType(rodeParam);
		rodeFld->setSource(calcualated);
	}
	radiusFld = setupField(CALC_RAD_X,CALC_RAD_Y,CALC_RAD_LBL,CALC_RAD_MSG);
	if (radiusFld) {
		radiusFld->setType(radiusParam);
		radiusFld->setSource(calcualated);
	}
	marginFld = setupField(MARGIN_X,MARGIN_Y,MARGIN_LBL,MARGIN_MSG);
	if (marginFld) {
		marginFld->setType(marginParam);
		marginFld->setSource(settings);
	}
	totalRadiusFld = setupField(CALC_TOTAL_X,CALC_TOTAL_Y,CALC_TOTAL_LBL,CALC_TOTAL_MSG);
	if (totalRadiusFld) {
		totalRadiusFld->setType(swingParam);
		totalRadiusFld->setSource(calcualated);
	}
		
	setFilePath(LOC_BTN);
	locationBtn = new setLocationBtn(LOC_BTN_X,LOC_BTN_Y,mFilePath);
	if (locationBtn) {
		locationBtn->setType(locParam);
		frame.setRect(locationBtn);
		frame.insetRect(-4);
		locationFrame = new rectObj(&frame);
		if (locationFrame) {
			locationBtn->setFrame(locationFrame);
			addObj(locationFrame);
			frame.x = frame.x - 4;
			frame.y = frame.y + 43;
			frame.width = frame.width + 16;
			itemlabel = new label(&frame,"Location");
			if (itemlabel) {
				itemlabel->setColors(&darkYellow);
				addObj(itemlabel);
			}
		}
		addObj(locationBtn);
	}
	
	setFilePath(WATCH_BTN);
	watchBtn = new setWatchBtn(WATCH_BTN_X,WATCH_BTN_Y,mFilePath);
	if (watchBtn) {
		addObj(watchBtn);
	}
	
	calculateItems();
}


void anchWtch::calculateItems(void) {

	float	depth;
	float	localScope;
	float	calcRode;
	float	calcRad;
	float localMargin;
	float	calcTotal;
	
	if (depthFld->getSource()==sensors) {			// From the depth sounder?
		depth = ourNavigator->getDepth();			// Fathoms.
	} else {
		depth = depthFld->getNumValue();
	}
	
	if (scopeFld->getSource()==settings) {			// From our param settings?
		localScope = scopeValue;						// Just a value.
	} else {
		localScope = scopeFld->getNumValue();
	}
	
	if (rodeFld->getSource()==calcualated) {						// We calcualte this?
		calcRode = depth * localScope;								// In fathoms.
	} else {
		calcRode = rodeFld->getNumValue();
	}
	
	if (radiusFld->getSource()==calcualated) {					// We calcualte this?
		calcRad = sqrt(abs(pow(calcRode,2) - pow(depth,2)));	// Fathoms, but..
		calcRad = calcRad * 6;											// Feet.
	} else {
		calcRad = radiusFld->getNumValue();
	}
	
	if (marginFld->getSource()==settings) {						// We look this up?
		localMargin = anchorMargin;									// In feet.
	} else {
		localMargin = marginFld->getNumValue();
	}
	
	if (totalRadiusFld->getSource()==calcualated) {				// We calcualte this. Really.
		calcTotal = calcRad + localMargin;							// In feet.
	} else {
		calcTotal = totalRadiusFld->getNumValue();
	}
	
	depthFld->setValue(depth);
	scopeFld->setValue(localScope);
	rodeFld->setValue(calcRode);
	radiusFld->setValue(calcRad);
	marginFld->setValue(localMargin);
	totalRadiusFld->setValue(calcTotal);
	
	if (locationBtn->useMark) {
		locationBtn->setSource(waypoint);
	} else {
		locationBtn->setSource(sensors);
	}
		
}
	
	
void anchWtch::loop(void) {  }


void anchWtch::drawSelf(void) { screen->fillScreen(&black); }


void anchWtch::closing(void) {  }
	
				
			
