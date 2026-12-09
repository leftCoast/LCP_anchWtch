#ifndef anchWtch_h
#define anchWtch_h

#include <rectObj.h>
#include <fontLabel.h>
#include	<lilOS.h>
#include <dispTools.h>
#include <navPrefs.h>

// ***************************************************************************************
// tinyLatLon
// ***************************************************************************************


class tinyLatLon :	public GPSLatLon {

	public:
				tinyLatLon(int inX,int inY);
	virtual	~tinyLatLon(void);
	
	virtual	void	setup(void);
};



// ***************************************************************************************
// setLocationBtn
// ***************************************************************************************


class setLocationBtn :	public iconButton {

	public:
				setLocationBtn(int xLoc,int yLoc,const char* path);
	virtual	~setLocationBtn(void);
	
	virtual	void	doAction(void);
};
	
	
	
// ***************************************************************************************
// setWatchBtn
// ***************************************************************************************


class setWatchBtn :	public iconButton {

	public:
				setWatchBtn(int xLoc,int yLoc,const char* path);
	virtual	~setWatchBtn(void);
	
	virtual	void	doAction(void);
};


// ***************************************************************************************
// watchFieldAddOn
// ***************************************************************************************


enum paramType {
	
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
	setByUser,
	waypoint
};


paramSource baseSource(paramType inParam);


class watchFieldAddOn {

	public:
				watchFieldAddOn(void);
	virtual	~watchFieldAddOn(void);
	
				void			setFrame(rectObj* inFrame);
				void			setType(paramType inParam);
				paramType	getType(void);
				bool			checkSource(paramSource inSource);
				void			setSource(paramSource inSource);
				paramSource	getSource(void);
				
				paramType	ourParamType;
				paramSource ourSource;
				rectObj*		ourFrame;
};



// **********************************************************************
// watchField
// **********************************************************************


class watchField :	public valueField,
							public watchFieldAddOn {

	public:
				watchField(rect* inRect,valueType inType,const char* inMsg);
	virtual	~watchField(void);
	
	virtual	void	doAction(void);
	virtual	void	updateValue(const char* newValue);
	
				rectObj*	ourFrame;
};



// **********************************************************************
// watchEditDbox
// **********************************************************************


class watchEditDbox :	public valueEditDbox {

	public:
				watchEditDbox(watchField* inField,const char* alertMsg,screenTypes inType=sType240x320);
	virtual	~watchEditDbox(void);
	
	virtual	void	handleCom(stdComs comID);	
				void	doReset(void);
				bool	getReset(void);
				
				bool	resetVal;
};



// **********************************************************************
// anchWtch
// **********************************************************************


class anchWtch :	public panel {

	public:
				anchWtch(int newAppID);
	virtual	~anchWtch(void);
	
				watchField*	setupField(int inX,int inY,const char* labelTxt,const char* inMsg);
	virtual	void			setup(void);				// Run once. do your setup here.
	virtual	void			loop(void);					// Run over and over. Do stuff here.
	virtual	void			drawSelf(void);			// If you want to draw your background, do it here.
	virtual	void			closing(void);				// Need to save anything before closing shop? Do it here.
				void			calculateItems(void);
				
				watchField*			depthFld;
				watchField*			scopeFld;
				watchField*			rodeFld;
				watchField*			marginFld;
				watchField*			radiusFld;
				watchField*			totalRadiusFld;
				setLocationBtn*	locationBtn;
				rectObj*				locationFrame;
				setWatchBtn*		watchBtn;
};
				

#endif