#ifndef anchorChart_h
#define anchorChart_h

#include <chartTools.h>
#include <navigation.h>
#include <drawObj.h>
#include <rectObj.h>
#include <label.h>



class pointObj :	public linkListObj {

	public:
				pointObj(point* inCenter);
	virtual	~pointObj(void);
	
				point aPoint;
};


	
class boatObj :	public circleObj {

	public:
				boatObj(point* inCenter);
	virtual	~boatObj(void);

				void	setPosition(point* newPos);
	virtual	void	drawSelf(void);
	
				linkList		ourTail;
				mapper		percent;
};



class anchorChart : public drawGroup {

	public:
				anchorChart(point* inCenter,int inRadius,globalPos* centerLoc,double radiusFt);
	virtual	~anchorChart(void);
	
				void	setup(void);
				void	setNavigator(navigation* inNav);
	virtual	void	drawSelf(void);
	virtual	void	idle(void);
	
				navigation* ourNav;
				globalPos	anchorPos;
				mapper		dist2Pix;
				timeObj		checkTimer;
				circleObj*	rangeCircle;
				circleObj*	centerPt;
				boatObj*		ourCurrentPos;
				label*		radiusFt;
				label*		range;
				label*		bearing;
				
};


#endif