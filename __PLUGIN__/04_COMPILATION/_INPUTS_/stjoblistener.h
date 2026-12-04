#ifndef STJOBLISTENER_H
#define STJOBLISTENER_H

#include <wx/wx.h>
#include "stvaluectrl.h"

/*
Ces classes sont assiocie a un stJob, 
stJobListener est une classe abstraite et les autres sont des classes polymorphes,
il en existe une par type de control
*/

class stJobListener {
protected:
	float _value;
public:
	/*
	Cette methode devra etre redefini par la classe fille
	elle est appelee par l'event
	*/
	virtual void OnEvent() = 0 ;

	/*
	Cette methode est appelee par le dispatcher,
	Elle cree un event qui sera process par stUiFrame

	On cree un event car c'est instable de manipuler les controls wx a partir du thread maya*/
	void SendEvent(float value);

	virtual ~stJobListener();
};

class checkboxListener : public stJobListener {
	wxCheckBox *_box;
public:
	checkboxListener(wxCheckBox *box);
	virtual void OnEvent();
};

class valueListener : public stJobListener {
	stValueCtrl *_valueCtrl;
public:
	valueListener(stValueCtrl *valueCtrl);

	virtual void OnEvent();
};

class offsetListener : public stJobListener {
	stValueCtrl *_valueCtrl;
public:
	offsetListener(stValueCtrl *valueCtrl);

	virtual void OnEvent();
};

class radioListener : public stJobListener {
	wxRadioButton *_locator;
	wxRadioButton *_manual;
public:
	radioListener(wxRadioButton *locator, wxRadioButton *manual);

	virtual void OnEvent();
};

#endif