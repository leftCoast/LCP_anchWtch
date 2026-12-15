#include <anchorChart.h>

#define CHECK_MS	250
#define TAIL_LEN	20
#define BOAT_RAD	5

// ***************************************************************************************
// pointObj - Holds our location history.
// ***************************************************************************************


pointObj::pointObj(point* inPoint)
	: linkListObj() { aPoint = *inPoint; }


pointObj::~pointObj(void) {  }
	


// ***************************************************************************************
// boatObj - What we're going to draw on the chart to show where our boat is.
// ***************************************************************************************


boatObj::boatObj(point* inCenter)
	: circleObj(inCenter,BOAT_RAD,&green) {
	
	percent.setValues(0,TAIL_LEN,100,0);
	setPosition(inCenter);
}


boatObj::~boatObj(void) {  }


void boatObj::setPosition(point* newPos) {

	pointObj*	newPt;
	pointObj*	oldLink;
	
	if (newPos) {
		if (newPos->x!=x||newPos->y!=y) {
			newPt = new pointObj(newPos);
			if (newPt) {
				centerRect(newPos);
				ourTail.addToEnd(newPt);
				if (ourTail.getCount()>TAIL_LEN) {
					oldLink = (pointObj*)ourTail.getFirst();
					if (oldLink) {
						ourTail.unlinkTop();
						delete(oldLink);
					}
				}
				centerRect(newPos);
				setNeedRefresh();
			}
		}
	}
}
	
	
void boatObj::drawSelf(void) {
	
	colorObj		aColor;
	point			centerPt;
	pointObj*	aPtObj;	
	int			tailCount;
	
	tailCount = ourTail.getCount();
	for (int i=0;i<tailCount;i++) {
		aPtObj = ourTail.getByIndex(i);
		if (aPtObj) {
			centerPt = aPtObj->aPoint;
			aColor.setColor(&green);
			aColor.blend(&black,round(percent.map(i)));
			screen->fillCircle(centerPt.x,centerPt.y,BOAT_RAD,&aColor);
		}
	}
	centerRect(&centerPt);
	//circleObj::drawSelf();
}
	


// ***************************************************************************************
// anchorChart - A ring with our current location plotted in it.
// ***************************************************************************************


anchorChart::anchorChart(point* inCenter,int inRadius,globalPos* centerLoc,double radiusFt)
	:drawGroup(1,1,1,1) {
	
	x = inCenter->x - inRadius;
	y = inCenter->y - inRadius;
	height = inRadius * 2;
	width	=  inRadius * 2;
	ourNav			= NULL;
	rangeCircle		= NULL;
	centerPt			= NULL;
	anchorPos.copyPos(centerLoc);
	checkTimer.setTime(CHECK_MS);
	dist2Pix.setValues(0,radiusFt,0,inRadius);
	Serial.println(radiusFt);
	setup();
}

	
anchorChart::~anchorChart(void) {  }
	

void anchorChart::setup(void) {

	point	center;
	int	radius;
	
	radius = width/2;
	center.x = radius;
	center.y = radius;
	rangeCircle = new circleObj(&center,radius,&white);
	if (rangeCircle) {
		addObj(rangeCircle);
	}
	/*
	ourCurrentPos = new circleObj(&center,3,&green);
	if (ourCurrentPos) {
		addObj(ourCurrentPos);
	}
	*/
	
	ourCurrentPos = new boatObj(&center);
	if (ourCurrentPos) {
		addObj(ourCurrentPos);
	}
	
	label* radiusLbl = new label(0,0,60,10,	"Radius   :");
	if (radiusLbl) {
		radiusLbl->setColors(&white,&black);
		addObj(radiusLbl);
	}
	label* rangeLbl = new label(0,10,60,10,	"Range    :");
	if (rangeLbl) {
		rangeLbl->setColors(&white,&black);
		addObj(rangeLbl);
	}
	label* bearingLbl = new label(0,20,60,10,	"Bearing  :");
	if (bearingLbl) {
		bearingLbl->setColors(&white,&black);
		addObj(bearingLbl);
	}
	
	radiusFt = new label(70,0,30,10,"");
	if (radiusFt) {
		radiusFt->setColors(&white,&black);
		radiusFt->setPrecision(0);
		addObj(radiusFt);
	}
	range = new label(70,10,30,10,"");
	if (range) {
		range->setColors(&white,&black);
		range->setPrecision(1);
		addObj(range);
	}
	bearing = new label(70,20,30,10,"");
	if (bearing) {
		bearing->setColors(&white,&black);
		bearing->setPrecision(0);
		addObj(bearing);
	}
	
	
	centerPt = new circleObj(&center,3,&red);
	if (centerPt) {
		addObj(centerPt);
	}
	
	hookup();
}
				
								
void anchorChart::setNavigator(navigation* inNav) {

	ourNav = inNav;
	anchorPos = ourNav->getAnchorPos();
}


void anchorChart::drawSelf(void) {  }


void anchorChart::idle(void) {
	
	double		distNm;
	double		feet;
	double		bearingDeg;
	double		bearingRad;
	double		distX;
	double		distY;
	point			newLoc;
	globalPos	ourPos;
	
	if (checkTimer.ding()) {
		if (ourNav) {
			if (ourNav->haveFix()) {
				ourPos = ourNav->getFix();
				distNm = anchorPos.distanceTo(&ourPos);
				feet = knToFeet(distNm);
				if (feet<ourNav->getRadiusFt()) {
					Serial.print("Feet : ");
					Serial.print(feet);
					Serial.print('\t');
					
					bearingDeg =  anchorPos.trueBearingTo(&ourPos);
					
					Serial.print("bearingDeg : ");
					Serial.println(bearingDeg,0);
					
					bearingRad = deg2rad(bearingDeg);
					distX = sin(bearingRad) * feet;
					distY = cos(bearingRad) * feet;
					
					Serial.print("distX,Y : ");
					Serial.print(distX,2);
					Serial.print(", ");
					Serial.println(distY,2);
					
					newLoc = rangeCircle->getCenter();
					newLoc.x += round(dist2Pix.map(distX));
					newLoc.y -= round(dist2Pix.map(distY));
					centerPt->setNeedRefresh();
					Serial.print("newLoc x,y : ");
					Serial.print(newLoc.x);
					Serial.print(", ");
					Serial.println(newLoc.y);
					Serial.println("-----");
					
					
					//ourCurrentPos->centerRect(&newLoc);
					//ourCurrentPos->setNeedRefresh();
					ourCurrentPos->setPosition(&newLoc);
					radiusFt->setValue(ourNav->getRadiusFt());
					range->setColors(&white,&black);
					range->setValue(feet);
					bearing->setValue(bearingDeg);
				} else {
					range->setColors(&red,&black);
					range->setValue("+++.+");
				}
			}
		}
		checkTimer.start();
	}
}
	
