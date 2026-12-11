#ifndef anchWtch_h
#define anchWtch_h

#include <rectObj.h>
#include <fontLabel.h>
#include	<lilOS.h>
#include <dispTools.h>
#include <navPrefs.h>


// ***************************************************************************************
// watchFieldAddOn - The bits that control source and colors for sourced data items. 
// ***************************************************************************************


enum paramType {
	
	noParam,
	depthParam,
	scopeParam,
	rodeParam,
	radiusParam,
	marginParam,
	swingParam,
	locParam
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



// ***************************************************************************************
// locChoiceDbox - Holds the button that swaps the boolean of the choice.
// ***************************************************************************************


class locChoiceDbox :	public alertObj {
	
	public:
				locChoiceDbox(const char* msg,listener* inListener);
	virtual	~locChoiceDbox(void);
		
				void	setMsg(void);
				void	changeChoice(void);
				bool	getChoice(void);
	virtual	void	handleCom(stdComs comID);
	
				bool		useMark;
				char*		markMsg;
				label*	markMsgLbl;
};


	
// ***************************************************************************************
// setLocationBtn - Click to set location choice from main screen.
// ***************************************************************************************


class setLocationBtn :	public iconButton,
								public listener,
								public watchFieldAddOn {

	public:
				setLocationBtn(int xLoc,int yLoc,const char* path);
	virtual	~setLocationBtn(void);
	
	virtual	void				doAction(void);
	virtual	void				handleCom(stdComs comID);
	
				eventSet			savedEventSet;
				locChoiceDbox*	ourDbox;
				alertObj*		ourAlert;
				bool				useMark;
};
	
	
	
// ***************************************************************************************
// setWatchBtn - Packes up the bits and fires off the anchor watch from the navigator.
// ***************************************************************************************


class setWatchBtn :	public iconButton,
							public watchFieldAddOn {

	public:
				setWatchBtn(int xLoc,int yLoc,const char* path);
	virtual	~setWatchBtn(void);
	
	virtual	void	doAction(void);
};



// ***************************************************************************************
// watchField - Base for the fields that hold values and can be overridden.
// ***************************************************************************************


class watchField :	public valueField,
							public watchFieldAddOn {

	public:
				watchField(rect* inRect,valueType inType,const char* inMsg);
	virtual	~watchField(void);
	
	virtual	void	doAction(void);
	virtual	void	updateValue(const char* newValue);
	
};



// ***************************************************************************************
// watchEditDbox - The dialog box that one sets or clears field defaults with.
// ***************************************************************************************


class watchEditDbox :	public valueEditDbox {

	public:
				watchEditDbox(watchField* inField,const char* alertMsg,screenTypes inType=sType240x320);
	virtual	~watchEditDbox(void);
	
	virtual	void	handleCom(stdComs comID);	
				void	doReset(void);
				bool	getReset(void);
				
				bool	resetVal;
};



// ***************************************************************************************
// anchWtch - Our main panel that holds it all.
// ***************************************************************************************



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