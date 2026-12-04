#ifndef STVALUECTRL_H
#define STVALUECTRL_H

#include <wx/wx.h>

/*Cette classe permet de creer les drag values*/
class stValueCtrl : public wxTextCtrl
{
	/*Pour restaurer la valeur lorsqu'une valeur invalide est entree*/
	wxString _lastvalue;
	/*Utilise pour sauvegarder la position de la souris lros d'un drag*/
	wxPoint _lastpos;
	/*
	attribut auquel est associe ce control
	*/
	wxString _attr;

	/*Valeur min et max du contorl*/
	float _min, _max;

	/*Utilise pour replacer la souris lros d'un drag*/
	wxTimer timer;

	/*Menu click droit*/
	wxMenu *popupMenu;
public:
	stValueCtrl(wxWindow *parent, wxWindowID id, bool readonly = false, float min = -10.e+37, float max = 10.e+37);

	/*Retourne de nom de l'attribut auquel le contro lest associe*/
	wxString getAttr() const;
	void setAttr(wxString attr);

	/*Methode demande par wx pour le dimensionnemetn a 'aide des sizer*/
	virtual wxSize DoGetBestSize() const;

	/*Methodes homologues a celles de wx*/
	virtual void SetValue(float value);
	virtual void ChangeValue(float value);
	virtual float GetValue();

	/*Affecte une valeur a l'attribut du control*/
	void setAttrValue(float value) const;

	/*Commence un drag*/
	void OnMiddleDown(wxMouseEvent& event);
	/*Lors d'un changement de valeur*/
	void OnChange(wxCommandEvent& event);
	void OnTimer(wxTimerEvent& event);
	void OnKillFocus(wxCommandEvent& event);

	/*Event menu popup*/
	void OnContextMenu(wxContextMenuEvent& event);
	void OnKey(wxCommandEvent& event);
	void OnCopy(wxCommandEvent& event);
	void OnPaste(wxCommandEvent& event);
	void OnDelete(wxCommandEvent& event);


	DECLARE_EVENT_TABLE()
};

#endif