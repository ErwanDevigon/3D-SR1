#ifndef STUIFRAME_H
#define STUIFRAME_H

#include <wx/wx.h>
#include <wx/notebook.h>
#include <wx/collpane.h>
#include <wx/gbsizer.h>

#include "stbutton.h"
#include "sttogglebutton.h"
#include "stjob.h"
#include "stvaluectrl.h"
#include "stlogo.h"

#include <map>

class stUiFrame: public wxFrame
{
public:

	std::map<wxWindow *, wxString> annotations;

	/*variables globales pour les objets selectionnes*/
	wxString _selected3DSR1CamShape, _selected3DSR1ZPPLocator, _selected3DSR1FOPLocator, _selected3DSR1NOPLocator, _selectedRefCam;
	
	/*nom de la camera actuellement selectionnee*/
	wxString _selected3DSR1Cam;

	stToggleButton *reduce;
	stToggleButton *beginner;

	/*onglets*/
	wxNotebook *notebook;
	wxBoxSizer* frameSizer;
	wxGridBagSizer *animSizer;

	/*
		Les trois panel qui seront affiche dans les onglets
	*/
	wxPanel* rigPane;
	wxPanel* animPane;
	wxPanel* renderPane;

	/*
		Panels pour les quatres parties + lignes de separation
	*/
	wxPanel* convPane;
	wxStaticLine *convLine;

	wxPanel* farPane;
	wxStaticLine *farLine;

	wxPanel* nearPane;
	wxStaticLine *nearLine;

	wxPanel* managementPane;
	wxStaticLine *managementLine;

	/*
	Les sizer des differents pane, on doit garder une reference
	sur eux car ils faut les modifier quand on passe en beginner ou expert
	*/
	wxGridBagSizer *convPaneSizer;
	wxGridBagSizer *farPaneSizer;
	wxGridBagSizer *nearPaneSizer;
	wxGridBagSizer *managementPaneSizer;

	/*Les boites expendable et leur lignes de separation*/
	wxCollapsiblePane* convBox;
	wxStaticLine *convBoxLine;
	wxCollapsiblePane* farBox;
	wxStaticLine *farBoxLine;
	wxCollapsiblePane* nearBox;
	wxStaticLine *nearBoxLine;
	wxCollapsiblePane* managementBox;
	wxStaticLine *managementBoxLine;

	/*
	Les sizer des differentes boites, on doit garder une reference
	sur eux car ils faut les modifier quand on passe en beginner ou expert
	*/
	wxGridBagSizer *convBoxSizer;
	wxGridBagSizer *farBoxSizer;
	wxGridBagSizer *nearBoxSizer;
	wxGridBagSizer *managementBoxSizer;

	/*les listes de camera de chaque panel*/
	wxListBox* rigList;
	wxListBox* animList;
	wxListBox* renderList;

	/*la liste des camera que l'on peut link*/
	wxListBox* linkList;

	/* check box show overscan */
	wxCheckBox* overscan;

	/*affichage le la camera link dans le panel anim*/
	wxTextCtrl* linkEdit;

	/*affichange de la distance des plans*/
	stValueCtrl* convValue;
	stValueCtrl* farValue;
	stValueCtrl* nearValue;

	/*utilisation du near plane*/
	wxCheckBox* nearUse;

	/*affichage des plans*/
	wxCheckBox* convShow;
	wxCheckBox* farShow;
	wxCheckBox* nearShow;

	/*
		radio boutons pour choisir entre locator et manual
	*/
	wxRadioButton *convLocator;
	wxRadioButton *convManual;
	wxRadioButton *farLocator;
	wxRadioButton *farManual;
	wxRadioButton *nearLocator;
	wxRadioButton *nearManual;

	/*Manual distance des plans*/
	stValueCtrl* convEdit;
	stValueCtrl* farEdit;
	stValueCtrl* nearEdit;

	/*Shift des plans*/
	stValueCtrl* convShift;
	stValueCtrl* farShift;
	stValueCtrl* nearShift;

	stValueCtrl* nearOffset;

	/*Les boutons render des deux onglets*/
	stToggleButton* animButton;
	stToggleButton* renderButton;

	/*
	On garde une reference sur les controls
	dela partie management car il faut les deplaer quand on change de mode
	beginner/expert
	*/
	stValueCtrl* offset;
	wxChoice* screenSize;
	wxChoice* stereoMode;
	wxChoice* cameraMode;

	stLogo* offsetLabel;
	stLogo* offsetArrow;
	stLogo* screenLabel;
	stLogo* stereoLabel;
	stLogo* cameraLabel;

	/*
	Controls de l'onglet render
	*/
	wxTextCtrl* summaryEdit;
	wxTextCtrl* warningText;

        stButton* selectButton;
        stButton* selectRefButton;
        stButton* deleteButton;

	/*Constructeur*/
	stUiFrame();


	/*Fonctions de creation de tous les controls de la fenetre*/
	wxBoxSizer* createmenu(wxPanel *parent);
	wxNotebook* createnotebook(wxPanel* parent);

	wxPanel* createrigpane(wxNotebook* parent);
	wxPanel* createanimpane(wxNotebook* parent);
	wxPanel* createrenderpane(wxNotebook* parent);

	wxPanel* createconvpane(wxPanel* parent);
	wxPanel* createfarpane(wxPanel* parent);
	wxPanel* createnearpane(wxPanel* parent);
	wxPanel* createmanagementpane(wxPanel* parent);

	wxCollapsiblePane* createconvbox(wxPanel* parent);
	wxCollapsiblePane* createfarbox(wxPanel* parent);
	wxCollapsiblePane* createnearbox(wxPanel* parent);
	wxCollapsiblePane* createmanagementbox(wxPanel* parent);

	/*Fonctions de passage en mode expert/beginner*/
	void setExpertConvLayout();
	void setBeginnerConvLayout();

	void setExpertFarLayout();
	void setBeginnerFarLayout();

	void setExpertNearLayout();
	void setBeginnerNearLayout();

	void setExpertManagementLayout();
	void setBeginnerManagementLayout();

	/*Selection d'un rig*/	
	void selectCamStereo(const wxString &selected3DSR1Cam);

	/*Met a jour al lsite des cams*/
	void updateCamList();

	/*Transfert*/
	void transfert2Locator(wxString attr, wxString locator);
	void transfert2Manual(wxString attr, wxString locator);

	/*Ajoute une annotation a un control qu isera affichee dans la status bar*/
	void AddAnnotation(wxWindow *wnd, wxString string);

	/*Pour l'affichage des annotation*/
	void OnMouseEnter(wxMouseEvent& event);
	void OnMouseLeave(wxMouseEvent& event);

	/*Event mode expand/reduce*/
	void OnReduce(wxCommandEvent& event);
	/*Event moe beginner/expert*/
	void OnBeginner(wxCommandEvent& event);

	/*Refraichi le fenetre quand on resize pour eviter des bugs d'affichage*/
	void OnResize(wxSizeEvent& event);

	/*Rafrachi le panel anim quand on expand un plan pour le redimmensionner*/
	void OnPaneChanged(wxCollapsiblePaneEvent &event);

	/*Events des boutons de rig management*/
	void OnCreateClick(wxCommandEvent& event);
	void OnDeleteClick(wxCommandEvent& event);
	void OnUpdateClick(wxCommandEvent& event);

	/*Event boutons anim/render*/
	void OnRenderClick(wxCommandEvent& event);

	void OnOverscanChanged(wxCommandEvent& event);

	/*Boutons select rig et camera*/
	void OnSelectClick(wxCommandEvent& event);
	void OnSelectLinkClick(wxCommandEvent& event);

	/*Bouton auto far*/
	void OnAutoFar(wxCommandEvent& event);

	/*
	Events des boutons des differents plans
	*/
	void OnSelectConvClick(wxCommandEvent& event);
	void OnSnapConvClick(wxCommandEvent& event);
	void OnCenterConvClick(wxCommandEvent& event);

	void OnSelectFarClick(wxCommandEvent& event);
	void OnSnapFarClick(wxCommandEvent& event);
	void OnCenterFarClick(wxCommandEvent& event);

	void OnSelectNearClick(wxCommandEvent& event);
	void OnSnapNearClick(wxCommandEvent& event);
	void OnCenterNearClick(wxCommandEvent& event);

	/*
	Events des boutons tranfert
	*/
	void OnLeftConvClick(wxCommandEvent& event);
	void OnRightConvClick(wxCommandEvent& event);
	void OnLeftFarClick(wxCommandEvent& event);
	void OnRightFarClick(wxCommandEvent& event);
	void OnLeftNearClick(wxCommandEvent& event);
	void OnRightNearClick(wxCommandEvent& event);

	/*
	Selection d'une camera quand on click sur les differentes listes
	*/
	void OnRigListClick(wxCommandEvent& event);
	void OnAnimListClick(wxCommandEvent& event);
	void OnRenderListClick(wxCommandEvent& event);

	/*
	Liaison d'une camera quand on click sur la liste des cameras
	*/
	void OnLinkListClick(wxCommandEvent& event);
	void OnNotebookChanged(wxNotebookEvent& event);

	/*
	Events lors d'un changement de valeurs d'un optionbox de management
	*/
	void OnScreenChanged(wxCommandEvent& event);
	void OnStereoChanged(wxCommandEvent& event);
	void OnCameraChanged(wxCommandEvent& event);

	/*
	Events des checkbox show plane
	*/
	void OnConvShowChanged(wxCommandEvent& event);
	void OnFarShowChanged(wxCommandEvent& event);
	void OnNearShowChanged(wxCommandEvent& event);

	void OnConvLocatorChanged(wxCommandEvent& event);
	void OnFarLocatorChanged(wxCommandEvent& event);
	void OnNearLocatorChanged(wxCommandEvent& event);

	/*
	Event checl box use safe zone
	*/
	void OnUseSafe(wxCommandEvent& event);

	/*
	Methode appelee par l'event creer par un job listener
	*/
	void OnJob(wxCommandEvent& event);

	/*
	Fermeture de la fenetre
	*/
	void OnClose(wxCloseEvent& event);

	/*
	Met a jour le text de summary des qu'une valeur a change
	*/
	void updateSummary();

	/*Grise ou degrise les controls de anim management*/
	void EnableRigSelection();
	void DisableRigSelection();

	DECLARE_EVENT_TABLE()
};

#endif
