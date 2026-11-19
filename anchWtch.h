#ifndef anchWtch_h
#define anchWtch_h

#include <rectObj.h>
#include <fontLabel.h>
#include	<lilOS.h>
#include <dispTools.h>
#include <navPrefs.h>


// **********************************************************************
// setLocationBtn
// **********************************************************************


class setLocationBtn :	public iconButton {

	public:
				setLocationBtn(int xLoc,int yLoc,const char* path);
	virtual	~setLocationBtn(void);
	
	virtual	void	doAction(void);
};
	
	
	
// **********************************************************************
// setWatchBtn
// **********************************************************************


class setWatchBtn :	public iconButton {

	public:
				setWatchBtn(int xLoc,int yLoc,const char* path);
	virtual	~setWatchBtn(void);
	
	virtual	void	doAction(void);
};

// **********************************************************************
// anchParam
// **********************************************************************

/*
Anchor wtch wants : Location & total radius
Location can be set by : Current GPS location or Picked from list or Set by user.
Total raduis can be set by : Calcualtioin (Radius + margin) or Set by user.
Raduis can be set by : Calcualtion (Depth, Rode) or Set by user.
Depth can be set by : Depth sounder or Set by user.
Rode can be set by : Calcualtion (Depth * ratio) or Picked from list or set by user.
Ratio can be set by : Saved parameter or Set by user(Temp or Saved)
Margin can be set by : Saved parameter or Set by user(Temp or saved)

class anchWatchSetup {

	public:
				anchWatchSetup(globalPos* inLocation, float inRadius)[
				~anchWatchSetup(void);
				
				gloablPos*	anchPos;
				float			anchRadius;
};

*/


enum paramChoice {
	
	noParam,
	depthParam,
	scopeParam,
	rodeParam,
	radiusParam,
	marginParam,
	swingParam
};


enum paramSource {

	settings,
	sensors,
	calcualated,
	setByUser
};


class anchParam {

	public:
				anchParam(paramChoice	ourType);
	virtual	~anchParam(void);
	
				void			setValue(float inValue,paramSource inSource);
				paramChoice getType(void);
				paramSource getSeouce(void);
				
				float			ourParam;
				paramChoice ourType;
				paramSource ourSource;		
};

// **********************************************************************
// watchField
// **********************************************************************


class watchField :	public valueField {

	public:
				watchField(rect* inRect,valueType inType,const char* inMsg);
	virtual	~watchField(void);
	
				void		seType(paramChoice inParam);
	virtual	void		updateValue(const char* newValue);
	
				paramChoice	ourType;
};


// **********************************************************************
// anchWtch
// **********************************************************************


class anchWtch :	public panel {

	public:
				anchWtch(int newAppID);
	virtual	~anchWtch(void);
	
				watchField*	setupField(int inX,int inY,const char* labelTxt,const char* inMsg);
	virtual	void			setup(void);		// Run once. do your setup here.
	virtual	void			loop(void);			// Run over and over. Do stuff here.
	virtual	void			drawSelf(void);	// If you want to draw your background, do it here.
	virtual	void			closing(void);		// Need to save anything before closing shop? Do it here.
				void			calculateItems(void);
				
				watchField*	depthFld;
				watchField*	scopeFld;
				watchField*	calcRodeFld;
				watchField*	marginFld;
				watchField*	calcRadiusFld;
				watchField*	totalRadiusFld;
				
				float	depth;
				float	calcRode;
				float	calcRad;
				float	calcTotal;
	
				setLocationBtn*	locationBtn;
				setWatchBtn*		watchBtn;
};
				

#endif