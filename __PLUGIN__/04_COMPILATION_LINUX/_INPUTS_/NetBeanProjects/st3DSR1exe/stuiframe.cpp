#include "stuiframe.h"

#include <wx/statline.h>
#include <wx/gbsizer.h>
#include <wx/listbox.h>

#include "stmayaexecute.h"
#include "vector3d.h"
#include "stimgfarm.h"
#include "stwndid.h"
#include "stapp.h"
#include "licensehandler.h"
#include "attrCache.h"

BEGIN_EVENT_TABLE(stUiFrame, wxFrame)
EVT_CLOSE(stUiFrame::OnClose)

EVT_BUTTON(ID_Reduce, stUiFrame::OnReduce)
EVT_BUTTON(ID_Beginner, stUiFrame::OnBeginner)

EVT_SIZE(stUiFrame::OnResize)

EVT_BUTTON(ID_Create, stUiFrame::OnCreateClick)
EVT_BUTTON(ID_Delete, stUiFrame::OnDeleteClick)

EVT_BUTTON(ID_Update, stUiFrame::OnUpdateClick)

EVT_BUTTON(ID_AnimAnim, stUiFrame::OnRenderClick)
EVT_BUTTON(ID_AnimRender, stUiFrame::OnRenderClick)

EVT_CHECKBOX(ID_Overscan, stUiFrame::OnOverscanChanged)

EVT_BUTTON(ID_AutoFar, stUiFrame::OnAutoFar)

EVT_BUTTON(ID_Select, stUiFrame::OnSelectClick)
EVT_BUTTON(ID_SelectLink, stUiFrame::OnSelectLinkClick)

EVT_BUTTON(ID_SelectConv, stUiFrame::OnSelectConvClick)
EVT_BUTTON(ID_SnapConv, stUiFrame::OnSnapConvClick)
EVT_BUTTON(ID_CenterConv, stUiFrame::OnCenterConvClick)

EVT_BUTTON(ID_SelectFar, stUiFrame::OnSelectFarClick)
EVT_BUTTON(ID_SnapFar, stUiFrame::OnSnapFarClick)
EVT_BUTTON(ID_CenterFar, stUiFrame::OnCenterFarClick)

EVT_BUTTON(ID_SelectNear, stUiFrame::OnSelectNearClick)
EVT_BUTTON(ID_SnapNear, stUiFrame::OnSnapNearClick)
EVT_BUTTON(ID_CenterNear, stUiFrame::OnCenterNearClick)

EVT_BUTTON(ID_LeftConv, stUiFrame::OnLeftConvClick)
EVT_BUTTON(ID_RightConv, stUiFrame::OnRightConvClick)

EVT_BUTTON(ID_LeftFar, stUiFrame::OnLeftFarClick)
EVT_BUTTON(ID_RightFar, stUiFrame::OnRightFarClick)

EVT_BUTTON(ID_LeftNear, stUiFrame::OnLeftNearClick)
EVT_BUTTON(ID_RightNear, stUiFrame::OnRightNearClick)

EVT_LISTBOX(ID_RigList, stUiFrame::OnRigListClick)
EVT_LISTBOX(ID_AnimList, stUiFrame::OnAnimListClick)
EVT_LISTBOX(ID_RenderList, stUiFrame::OnRenderListClick)

EVT_LISTBOX(ID_LinkList, stUiFrame::OnLinkListClick)

EVT_NOTEBOOK_PAGE_CHANGED(ID_Notebook, stUiFrame::OnNotebookChanged)

EVT_CHOICE(ID_Camera, stUiFrame::OnCameraChanged)
EVT_CHOICE(ID_Screen, stUiFrame::OnScreenChanged)
EVT_CHOICE(ID_Stereo, stUiFrame::OnStereoChanged)

EVT_CHECKBOX(ID_ConvShow, stUiFrame::OnConvShowChanged)
EVT_CHECKBOX(ID_FarShow, stUiFrame::OnFarShowChanged)
EVT_CHECKBOX(ID_NearShow, stUiFrame::OnNearShowChanged)

EVT_RADIOBUTTON(ID_ConvLocator, stUiFrame::OnConvLocatorChanged)
EVT_RADIOBUTTON(ID_FarLocator, stUiFrame::OnFarLocatorChanged)
EVT_RADIOBUTTON(ID_NearLocator, stUiFrame::OnNearLocatorChanged)
EVT_RADIOBUTTON(ID_ConvManual, stUiFrame::OnConvLocatorChanged)
EVT_RADIOBUTTON(ID_FarManual, stUiFrame::OnFarLocatorChanged)
EVT_RADIOBUTTON(ID_NearManual, stUiFrame::OnNearLocatorChanged)

EVT_CHECKBOX(ID_UseSafe, stUiFrame::OnUseSafe)

EVT_BUTTON(ID_Job, stUiFrame::OnJob)
END_EVENT_TABLE()



/*Cree les boutons expand et reduce*/
wxBoxSizer* stUiFrame::createmenu(wxPanel *parent) {
    reduce = new stToggleButton(parent, ID_Reduce, std::pair<wxString, wxString > (L"Reduce_Window.BMP", L"Expand_Window.BMP"));
    AddAnnotation(reduce, L"Expand or reduce the user interface");

    beginner = new stToggleButton(parent, ID_Beginner, std::pair<wxString, wxString > (L"Easy_Mode.BMP", L"Advanced_Mode.BMP"));
    AddAnnotation(beginner, L"Switch between easy and advanced modes");

    wxBoxSizer* menuSizer = new wxBoxSizer(wxHORIZONTAL);
    menuSizer->Add(reduce);
    menuSizer->AddSpacer(1);
    menuSizer->Add(beginner);
    return menuSizer;
}

/*Cree le panel avec les onglets*/
wxNotebook* stUiFrame::createnotebook(wxPanel *parent) {
    wxNotebook *nb = new wxNotebook(parent, ID_Notebook);

    wxPanel *rig = createrigpane(nb);
    wxPanel *anim = createanimpane(nb);
    wxPanel *render = createrenderpane(nb);

    nb->AddPage(rig, L"Rig Management");
    nb->AddPage(anim, L"Anim Management");
    nb->AddPage(render, L"Render Management");
    nb->SetSelection(0);

    return nb;
}

/*Cree l'onglet rig management*/
wxPanel* stUiFrame::createrigpane(wxNotebook* parent) {
    wxScrolledWindow* panel = new wxScrolledWindow(parent);
    rigPane = panel;

    panel->SetBackgroundColour(wxColour(L"#444444"));
    panel->SetForegroundColour(wxColour(L"#c7c7c7"));

    /*Composants de la partie rig*/
    stButton* createButton = new stButton(panel, ID_Create, L"create_3dsr1_rig.BMP");
    AddAnnotation(createButton, L"Create a 3DSR1 Rig");
    deleteButton = new stButton(panel, ID_Delete, L"delete_3dsr1_rig.BMP");
    AddAnnotation(deleteButton, L"Delete a 3DSR1 Rig");

    //stLogo* rigLabel = new stLogo(panel, wxID_ANY, L"txt_rig_list.BMP");
    rigList = new wxListBox(panel, ID_RigList);
    AddAnnotation(rigList, L"Choose Stereo Rig to access its attributes");

    /*Composants de la partie list*/
    stLogo* linkLabel = new stLogo(panel, wxID_ANY, L"camera_linking.BMP");

    linkList = new wxListBox(panel, ID_LinkList);
    AddAnnotation(linkList, L"Select target camera to use as reference");

    stButton* updateButton = new stButton(panel, ID_Update, L"update_cam_list.BMP");
    AddAnnotation(updateButton, L"Update Cameras List");

    wxGridBagSizer *sizer = new wxGridBagSizer(10, 10);
    /*Creation de la partie rig*/
    stLogo *topLogo = new stLogo(panel, wxID_ANY, L"logo_small.BMP");
    sizer->Add(topLogo, wxGBPosition(0, 0), wxGBSpan(1, 2), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);
    AddAnnotation(topLogo, L"www.3d-sr1.com");

    sizer->Add(new wxStaticLine(panel, wxID_ANY, wxDefaultPosition, wxSize(1, 1)), wxGBPosition(1, 0), wxGBSpan(1, 3), wxEXPAND | wxALIGN_CENTER_VERTICAL);

    sizer->Add(rigList, wxGBPosition(2, 0), wxGBSpan(1, 3), wxEXPAND);

    sizer->Add(createButton, wxGBPosition(3, 0), wxGBSpan(1, 1), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL | wxEXPAND);
    sizer->Add(deleteButton, wxGBPosition(3, 1), wxGBSpan(1, 1), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL | wxEXPAND);

    /*Creation de la partie linking*/
    sizer->Add(new wxStaticLine(panel, wxID_ANY, wxDefaultPosition, wxSize(1, 1)), wxGBPosition(4, 0), wxGBSpan(1, 3), wxEXPAND | wxALIGN_CENTER_VERTICAL);

    sizer->Add(linkLabel, wxGBPosition(5, 0), wxGBSpan(1, 1), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);
    sizer->Add(linkList, wxGBPosition(6, 0), wxGBSpan(1, 3), wxEXPAND);
    sizer->Add(updateButton, wxGBPosition(7, 0), wxGBSpan(1, 1), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL | wxEXPAND);

    /*Logo du bas*/
    sizer->Add(new wxStaticLine(panel, wxID_ANY, wxDefaultPosition, wxSize(1, 1)), wxGBPosition(8, 0), wxGBSpan(1, 3), wxEXPAND | wxALIGN_CENTER_VERTICAL);
    stLogo *bottomLogo = new stLogo(panel, wxID_ANY, L"logo.BMP");
    sizer->Add(bottomLogo, wxGBPosition(9, 0), wxGBSpan(1, 3), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL | wxEXPAND);
    AddAnnotation(bottomLogo, L"www.3d-sr1.com");

    /*Permet de dire quelles colonnes et lignes sont redimensionnables*/
    sizer->AddGrowableCol(2, 1);
    //sizer->AddGrowableRow(2, 1);
    sizer->AddGrowableRow(6, 1);

    wxBoxSizer *spaceSizer = new wxBoxSizer(wxHORIZONTAL);
    spaceSizer->AddSpacer(5);
    spaceSizer->Add(sizer, wxEXPAND);
    spaceSizer->AddSpacer(5);
    panel->SetSizer(spaceSizer);

    sizer->Fit(panel);
    sizer->SetSizeHints(panel);
    panel->SetScrollbars(10, 10, 500, 500);

    return panel;
}

/*Cree l'onglet anim management*/
wxPanel* stUiFrame::createanimpane(wxNotebook* parent) {
    wxScrolledWindow* panel = new wxScrolledWindow(parent);
    animPane = panel;

    panel->SetBackgroundColour(wxColour(L"#444444"));
    panel->SetForegroundColour(wxColour(L"#c7c7c7"));

    /*Composants de l'entete*/
    animButton = new stToggleButton(panel, ID_AnimAnim, std::pair<wxString, wxString > (L"anim_mode.BMP", L"render_mode.BMP"));
    AddAnnotation(animButton, L"Switch between Animation and Render Modes");

    /*Composants de la partie list des rig*/
    stButton* updateButton = new stButton(panel, ID_Update, L"refresh_icon.BMP");
    AddAnnotation(updateButton, L"Update Cameras List");

    stLogo* rigLabel = new stLogo(panel, wxID_ANY, L"txt_rig_list.BMP");

    overscan = new wxCheckBox(panel, ID_Overscan, wxEmptyString);
    AddAnnotation(overscan, L"Show Resolution Gate and Overscan");

    stLogo* overscanLabel = new stLogo(panel, wxID_ANY, L"show_overscan.BMP");

    animList = new wxListBox(panel, ID_AnimList);
    AddAnnotation(animList, L"Choose Stereo Rig to access its attributes");

    selectButton = new stButton(panel, ID_Select, L"select_3dsr1.BMP");
    AddAnnotation(selectButton, L"Select the 3DSR1 Rig in viewport");

    stLogo* linkLabel = new stLogo(panel, wxID_ANY, L"txt_linked_camera.BMP");

    linkEdit = new wxTextCtrl(panel, wxID_ANY, L"", wxDefaultPosition, wxDefaultSize, wxTE_READONLY);
    AddAnnotation(linkEdit, L"Displays the name of the Reference Camera attached to the selected 3DSR1 rig");

    selectRefButton = new stButton(panel, ID_SelectLink, L"select_ref_cam.BMP");
    AddAnnotation(selectRefButton, L"Select linked camera in viewport");

    /*Creation du layout*/

    wxGridBagSizer *sizer = new wxGridBagSizer(10, 10);
    animSizer = sizer;
    stLogo *topLogo = new stLogo(panel, wxID_ANY, L"logo_small.BMP");
    sizer->Add(topLogo, wxGBPosition(0, 0), wxGBSpan(1, 2), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);
    AddAnnotation(topLogo, L"www.3d-sr1.com");

    wxBoxSizer *animSizer = new wxBoxSizer(wxHORIZONTAL);
    /*Espace entre logo et bouton render*/
    animSizer->AddSpacer(35);
    animSizer->Add(animButton, 1, wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);
    sizer->Add(animSizer, wxGBPosition(0, 2), wxGBSpan(1, 1), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);

    sizer->Add(new wxStaticLine(panel, wxID_ANY, wxDefaultPosition, wxSize(1, 1)), wxGBPosition(1, 0), wxGBSpan(1, 3), wxEXPAND);

    /*Bouton update et check box overscan*/
    sizer->Add(updateButton, wxGBPosition(2, 0), wxGBSpan(1, 1), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);
    sizer->Add(rigLabel, wxGBPosition(2, 1), wxGBSpan(1, 1), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);
    wxBoxSizer* overscanSizer = new wxBoxSizer(wxHORIZONTAL);
    overscanSizer->Add(overscan, wxALIGN_RIGHT | wxALIGN_CENTER_VERTICAL);
    overscanSizer->Add(overscanLabel, wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL | wxEXPAND);
    sizer->Add(overscanSizer, wxGBPosition(2, 2), wxGBSpan(1, 1), wxALIGN_RIGHT | wxALIGN_CENTER_VERTICAL);

    sizer->Add(animList, wxGBPosition(3, 0), wxGBSpan(1, 3), wxEXPAND);

    sizer->Add(selectButton, wxGBPosition(4, 0), wxGBSpan(1, 3), wxALIGN_CENTER_HORIZONTAL | wxALIGN_CENTER_VERTICAL);

    sizer->Add(linkLabel, wxGBPosition(5, 0), wxGBSpan(1, 2), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);

    sizer->Add(linkEdit, wxGBPosition(6, 0), wxGBSpan(1, 3), wxEXPAND);
    sizer->Add(selectRefButton, wxGBPosition(7, 0), wxGBSpan(1, 3), wxALIGN_CENTER_HORIZONTAL | wxALIGN_CENTER_VERTICAL);

    /*Creation de la partie des plans*/

    /*Convergence*/
    convLine = new wxStaticLine(panel, wxID_ANY, wxDefaultPosition, wxSize(1, 1));
    sizer->Add(convLine, wxGBPosition(8, 0), wxGBSpan(1, 3), wxEXPAND);
    convPane = createconvpane(panel);
    sizer->Add(convPane, wxGBPosition(9, 0), wxGBSpan(1, 3), wxEXPAND);

    /*Far*/
    farLine = new wxStaticLine(panel, wxID_ANY, wxDefaultPosition, wxSize(1, 1));
    sizer->Add(farLine, wxGBPosition(10, 0), wxGBSpan(1, 3), wxEXPAND);
    farPane = createfarpane(panel);
    sizer->Add(farPane, wxGBPosition(11, 0), wxGBSpan(1, 3), wxEXPAND);

    /*Near*/
    nearLine = new wxStaticLine(panel, wxID_ANY, wxDefaultPosition, wxSize(1, 1));
    sizer->Add(nearLine, wxGBPosition(12, 0), wxGBSpan(1, 3), wxEXPAND);
    nearPane = createnearpane(panel);
    sizer->Add(nearPane, wxGBPosition(13, 0), wxGBSpan(1, 3), wxEXPAND);

    /*STEREO Management*/
    managementLine = new wxStaticLine(panel, wxID_ANY, wxDefaultPosition, wxSize(1, 1));
    sizer->Add(managementLine, wxGBPosition(14, 0), wxGBSpan(1, 3), wxEXPAND);
    managementPane = createmanagementpane(panel);
    sizer->Add(managementPane, wxGBPosition(15, 0), wxGBSpan(1, 3), wxEXPAND);

    /*Permet de dire quelles colonnes et lignes sont redimensionnables*/
    sizer->AddGrowableCol(2, 1);
    //sizer->AddGrowableRow(3, 1);

    wxBoxSizer *spaceSizer = new wxBoxSizer(wxHORIZONTAL);
    spaceSizer->AddSpacer(5);
    spaceSizer->Add(sizer, wxEXPAND);
    spaceSizer->AddSpacer(5);
    panel->SetSizer(spaceSizer);
    spaceSizer->Fit(panel);
    spaceSizer->SetSizeHints(panel);
    panel->SetScrollbars(10, 10, 500, 500);


    return panel;
}

/*Cree l'onglet render management*/
wxPanel* stUiFrame::createrenderpane(wxNotebook* parent) {
    wxScrolledWindow* panel = new wxScrolledWindow(parent);
    renderPane = panel;

    panel->SetBackgroundColour(wxColour(L"#444444"));
    panel->SetForegroundColour(wxColour(L"#c7c7c7"));

    renderButton = new stToggleButton(panel, ID_AnimRender, std::pair<wxString, wxString > (L"anim_mode.BMP", L"render_mode.BMP"));
    AddAnnotation(renderButton, L"Switch between Animation and Render Modes");

    /*Composants de la partie list des rig*/
    stLogo* rigLabel = new stLogo(panel, wxID_ANY, L"txt_rig_list.BMP");
    renderList = new wxListBox(panel, ID_RenderList);
    AddAnnotation(renderList, L"Choose Stereo Rig to access its attributes");

    stLogo* summaryLabel = new stLogo(panel, wxID_ANY, L"txt_summary.BMP");

    summaryEdit = new wxTextCtrl(panel, wxID_ANY, L"", wxDefaultPosition, wxDefaultSize, wxTE_MULTILINE | wxTE_READONLY);
    summaryEdit->SetBackgroundColour(wxColour(L"#d4d0c8"));

    warningText = new wxTextCtrl(panel, wxID_ANY, L"", wxDefaultPosition, wxDefaultSize, wxTE_MULTILINE | wxTE_READONLY | wxBORDER_NONE | wxTE_NO_VSCROLL);
    warningText->SetFont(wxFont(8, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL));
    warningText->SetForegroundColour(wxColour(L"#c7c7c7"));
    warningText->SetBackgroundColour(wxColour(L"#444444"));

    wxGridBagSizer *sizer = new wxGridBagSizer(10, 10);
    stLogo *topLogo = new stLogo(panel, wxID_ANY, L"logo_small.BMP");
    sizer->Add(topLogo, wxGBPosition(0, 0), wxGBSpan(1, 1), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);
    AddAnnotation(topLogo, L"www.3d-sr1.com");

    wxBoxSizer *animSizer = new wxBoxSizer(wxHORIZONTAL);
    animSizer->AddSpacer(35);
    animSizer->Add(renderButton, 1, wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);
    sizer->Add(animSizer, wxGBPosition(0, 1), wxGBSpan(1, 1), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);

    sizer->Add(new wxStaticLine(panel, wxID_ANY, wxDefaultPosition, wxSize(1, 1)), wxGBPosition(1, 0), wxGBSpan(1, 2), wxEXPAND);

    sizer->Add(rigLabel, wxGBPosition(2, 0), wxGBSpan(1, 1), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);

    sizer->Add(renderList, wxGBPosition(3, 0), wxGBSpan(1, 2), wxEXPAND);

    sizer->Add(summaryLabel, wxGBPosition(4, 0), wxGBSpan(1, 1), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);

    wxSizerItem *summaryItem = sizer->Add(summaryEdit, wxGBPosition(5, 0), wxGBSpan(1, 2), wxEXPAND);

    wxSize summaryMin = summaryItem->GetMinSize();
    summaryMin.SetHeight(200);
    summaryItem->SetMinSize(summaryMin);

    sizer->Add(warningText, wxGBPosition(6, 0), wxGBSpan(1, 2), wxEXPAND);


    /*Permet de dire quelles colonnes et lignes sont redimensionnables*/
    sizer->AddGrowableCol(1, 1);
    sizer->AddGrowableRow(5, 1);

    wxBoxSizer *spaceSizer = new wxBoxSizer(wxHORIZONTAL);
    spaceSizer->AddSpacer(5);
    spaceSizer->Add(sizer, wxEXPAND);
    spaceSizer->AddSpacer(5);
    panel->SetSizer(spaceSizer);

    spaceSizer->Fit(panel);
    spaceSizer->SetSizeHints(panel);
    panel->SetScrollbars(10, 10, 500, 500);

    return panel;
}

/*Cree les pane des 4 groupes*/
wxPanel* stUiFrame::createconvpane(wxPanel* parent) {
    wxPanel *panel = new wxPanel(parent);
    panel->SetBackgroundColour(wxColour(L"#5b3c3c"));

    stLogo* planeLabel = new stLogo(panel, wxID_ANY, L"txt_convergence_plane_red.BMP");

    convValue = new stValueCtrl(panel, wxID_ANY, true);
    convValue->SetBackgroundColour(wxColour(L"#d4d0c8"));
    AddAnnotation(convValue, L"Convergence Plane Distance (Monitoring)");

    convShow = new wxCheckBox(panel, ID_ConvShow, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxALIGN_LEFT);
    convShow->SetFont(wxFont(10, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL));
    convShow->SetForegroundColour(wxColour(L"#c7c7c7"));
    AddAnnotation(convShow, L"Show or Hide Convergence Plane");

    stLogo* showLabel = new stLogo(panel, wxID_ANY, L"txt_show_plane_red.BMP");

    wxGridBagSizer *sizer = new wxGridBagSizer(10, 10);
    convPaneSizer = sizer;

    /*Creation de layout de l'entete*/
    sizer->Add(planeLabel, wxGBPosition(0, 0), wxGBSpan(1, 1), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);
    sizer->Add(convValue, wxGBPosition(0, 1), wxGBSpan(1, 1), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);

    wxBoxSizer* showSizer = new wxBoxSizer(wxHORIZONTAL);
    showSizer->Add(showLabel, wxALIGN_RIGHT | wxALIGN_CENTER_VERTICAL | wxEXPAND);
    showSizer->AddSpacer(5);
    showSizer->Add(convShow, wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);
    sizer->Add(showSizer, wxGBPosition(1, 0), wxGBSpan(1, 1), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);

    convBox = createconvbox(panel);
    sizer->Add(convBox, wxGBPosition(2, 0), wxGBSpan(1, 2), wxEXPAND);
    convBoxLine = new wxStaticLine(panel, wxID_ANY, wxDefaultPosition, wxSize(1, 2));
    sizer->Add(convBoxLine, wxGBPosition(3, 0), wxGBSpan(1, 2), wxEXPAND);

    sizer->AddGrowableCol(1, 1);

    panel->SetSizer(sizer);
    sizer->Fit(panel);

    return panel;
}

wxPanel* stUiFrame::createfarpane(wxPanel* parent) {
    wxPanel *panel = new wxPanel(parent);

    panel->SetBackgroundColour(wxColour(L"#3f513f"));

    stLogo* planeLabel = new stLogo(panel, wxID_ANY, L"txt_far_plane_green.BMP");

    farValue = new stValueCtrl(panel, wxID_ANY, true);
    farValue->SetBackgroundColour(wxColour(L"#d4d0c8"));
    AddAnnotation(farValue, L"Far Plane Distance (Monitoring)");

    farShow = new wxCheckBox(panel, ID_FarShow, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxALIGN_LEFT);
    farShow->SetFont(wxFont(10, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL));
    farShow->SetForegroundColour(wxColour(L"#c7c7c7"));
    AddAnnotation(farShow, L"Show or Hide Far Plane in Viewport");

    stLogo* showLabel = new stLogo(panel, wxID_ANY, L"txt_show_plane_green.BMP");

    stButton* autoFar = new stButton(panel, ID_AutoFar, L"auto_far_distance.BMP");
    AddAnnotation(autoFar, L"Automatically sets the Far Plane distance for the scene");

    wxGridBagSizer *sizer = new wxGridBagSizer(10, 10);
    farPaneSizer = sizer;

    /*Creation de layout de l'entete*/
    sizer->Add(planeLabel, wxGBPosition(0, 0), wxGBSpan(1, 1), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);
    sizer->Add(farValue, wxGBPosition(0, 1), wxGBSpan(1, 1), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);

    wxBoxSizer* showSizer = new wxBoxSizer(wxHORIZONTAL);
    showSizer->Add(showLabel, wxALIGN_RIGHT | wxALIGN_CENTER_VERTICAL | wxEXPAND);
    showSizer->AddSpacer(5);
    showSizer->Add(farShow, wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);
    sizer->Add(showSizer, wxGBPosition(1, 0), wxGBSpan(1, 1), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);
    sizer->Add(autoFar, wxGBPosition(1, 1), wxGBSpan(1, 1), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);

    farBox = createfarbox(panel);
    sizer->Add(farBox, wxGBPosition(2, 0), wxGBSpan(1, 2), wxEXPAND);
    farBoxLine = new wxStaticLine(panel, wxID_ANY, wxDefaultPosition, wxSize(1, 2));
    sizer->Add(farBoxLine, wxGBPosition(3, 0), wxGBSpan(1, 2), wxEXPAND);

    sizer->AddGrowableCol(1, 1);

    panel->SetSizer(sizer);
    sizer->Fit(panel);

    return panel;
}

wxPanel* stUiFrame::createnearpane(wxPanel* parent) {
    wxPanel *panel = new wxPanel(parent);

    panel->SetBackgroundColour(wxColour(L"#41414a"));

    stLogo* planeLabel = new stLogo(panel, wxID_ANY, L"txt_near_plane_blue.BMP");

    nearValue = new stValueCtrl(panel, wxID_ANY, true);
    nearValue->SetBackgroundColour(wxColour(L"#d4d0c8"));
    AddAnnotation(nearValue, L"Near Plane Distance (Monitoring)");

    nearShow = new wxCheckBox(panel, ID_NearShow, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxALIGN_LEFT);
    nearShow->SetFont(wxFont(10, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL));
    nearShow->SetForegroundColour(wxColour(L"#c7c7c7"));
    AddAnnotation(nearShow, L"Show or Hide Near Plane in Viewport");

    stLogo* showLabel = new stLogo(panel, wxID_ANY, L"txt_show_plane_blue.BMP");

    nearUse = new wxCheckBox(panel, ID_UseSafe, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxALIGN_RIGHT);
    nearUse->SetFont(wxFont(10, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL));
    nearUse->SetForegroundColour(wxColour(L"#c7c7c7"));
    AddAnnotation(nearUse, L"Enable or disable Safe zone");

    stLogo* useLabel = new stLogo(panel, wxID_ANY, L"txt_use_safe_zone_blue_2.BMP");


    wxGridBagSizer *sizer = new wxGridBagSizer(10, 10);
    nearPaneSizer = sizer;

    /*Creation de layout de l'entete*/
    sizer->Add(planeLabel, wxGBPosition(0, 0), wxGBSpan(1, 1), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);
    sizer->Add(nearValue, wxGBPosition(0, 1), wxGBSpan(1, 1), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);

    wxBoxSizer* showSizer = new wxBoxSizer(wxHORIZONTAL);
    showSizer->Add(showLabel, wxALIGN_RIGHT | wxALIGN_CENTER_VERTICAL | wxEXPAND);
    showSizer->AddSpacer(5);
    showSizer->Add(nearShow, wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);
    sizer->Add(showSizer, wxGBPosition(1, 0), wxGBSpan(1, 1), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);

    wxBoxSizer* useSizer = new wxBoxSizer(wxHORIZONTAL);
    useSizer->Add(nearUse, wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);
    useSizer->AddSpacer(5);
    useSizer->Add(useLabel, wxALIGN_RIGHT | wxALIGN_CENTER_VERTICAL | wxEXPAND);
    sizer->Add(useSizer, wxGBPosition(1, 1), wxGBSpan(1, 1), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);

    nearBox = createnearbox(panel);
    sizer->Add(nearBox, wxGBPosition(2, 0), wxGBSpan(1, 2), wxEXPAND);
    nearBoxLine = new wxStaticLine(panel, wxID_ANY, wxDefaultPosition, wxSize(1, 2));
    sizer->Add(nearBoxLine, wxGBPosition(3, 0), wxGBSpan(1, 2), wxEXPAND);

    sizer->AddGrowableCol(1, 1);

    panel->SetSizer(sizer);
    sizer->Fit(panel);

    return panel;
}

wxPanel* stUiFrame::createmanagementpane(wxPanel* parent) {
    wxPanel *panel = new wxPanel(parent);
    panel->SetBackgroundColour(wxColour(L"#444444"));

    stLogo* panelLabel = new stLogo(panel, wxID_ANY, L"txt_stereo_management.BMP");

    wxGridBagSizer *sizer = new wxGridBagSizer(10, 10);
    managementPaneSizer = sizer;

    /*Creation de layout de l'entete*/
    sizer->Add(panelLabel, wxGBPosition(0, 0), wxGBSpan(1, 2), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);
    managementBox = createmanagementbox(panel);
    sizer->Add(managementBox, wxGBPosition(1, 0), wxGBSpan(1, 2), wxEXPAND);
    managementBoxLine = new wxStaticLine(panel, wxID_ANY, wxDefaultPosition, wxSize(1, 2));
    sizer->Add(managementBoxLine, wxGBPosition(2, 0), wxGBSpan(1, 2), wxEXPAND);

    sizer->AddGrowableCol(1, 1);

    panel->SetSizer(sizer);
    sizer->Fit(panel);
    //sizer->SetSizeHints(panel);

    return panel;
}

void stUiFrame::setExpertConvLayout() {
    convPaneSizer->Detach(convEdit);
    convEdit->Reparent(convBox->GetPane());
    convBoxSizer->Add(convEdit, wxGBPosition(1, 5), wxGBSpan(3, 1), wxALIGN_CENTER_HORIZONTAL | wxALIGN_CENTER_VERTICAL);

    convPaneSizer->Add(convValue, wxGBPosition(0, 1), wxGBSpan(1, 1), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);
    convPaneSizer->Show(convValue);
    convPaneSizer->Show(convBox);
    convPaneSizer->Show(convBoxLine);

    convBox->GetPane()->Layout();
}

void stUiFrame::setBeginnerConvLayout() {
    convPaneSizer->Hide(convBox);
    convPaneSizer->Hide(convBoxLine);

    convPaneSizer->Hide(convValue);
    convPaneSizer->Detach(convValue);

    convBoxSizer->Detach(convEdit);
    convEdit->Reparent(convPane);

    convPaneSizer->Add(convEdit, wxGBPosition(0, 1), wxGBSpan(1, 1), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);
}

void stUiFrame::setExpertFarLayout() {
    farPaneSizer->Detach(farEdit);
    farEdit->Reparent(farBox->GetPane());
    farBoxSizer->Add(farEdit, wxGBPosition(1, 5), wxGBSpan(3, 1), wxALIGN_CENTER_HORIZONTAL | wxALIGN_CENTER_VERTICAL);

    farPaneSizer->Add(farValue, wxGBPosition(0, 1), wxGBSpan(1, 1), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);
    farPaneSizer->Show(farValue);
    farPaneSizer->Show(farBox);
    farPaneSizer->Show(farBoxLine);

    farBox->GetPane()->Layout();
}

void stUiFrame::setBeginnerFarLayout() {
    farPaneSizer->Hide(farBox);
    farPaneSizer->Hide(farBoxLine);

    farPaneSizer->Hide(farValue);
    farPaneSizer->Detach(farValue);

    farBoxSizer->Detach(farEdit);
    farEdit->Reparent(farPane);

    farPaneSizer->Add(farEdit, wxGBPosition(0, 1), wxGBSpan(1, 1), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);
}

void stUiFrame::setExpertNearLayout() {
    animSizer->Show(nearLine);
    animSizer->Show(nearPane);

    nearBox->GetPane()->Layout();
}

void stUiFrame::setBeginnerNearLayout() {
    animSizer->Hide(nearLine);
    animSizer->Hide(nearPane);

    nearPane->Layout();
    animPane->Layout();
}

void stUiFrame::setExpertManagementLayout() {
    managementPaneSizer->Detach(screenLabel);
    managementPaneSizer->Detach(screenSize);
    managementPaneSizer->Detach(offsetArrow);
    managementPaneSizer->Detach(offsetLabel);
    managementPaneSizer->Detach(offset);

    screenLabel->Reparent(managementBox->GetPane());
    screenSize->Reparent(managementBox->GetPane());
    offsetArrow->Reparent(managementBox->GetPane());
    offsetLabel->Reparent(managementBox->GetPane());
    offset->Reparent(managementBox->GetPane());

    managementBoxSizer->Add(screenLabel, wxGBPosition(0, 0), wxGBSpan(1, 1), wxEXPAND);
    managementBoxSizer->Add(screenSize, wxGBPosition(0, 1), wxGBSpan(1, 3), wxEXPAND);
    managementBoxSizer->Add(offsetArrow, wxGBPosition(1, 0), wxGBSpan(1, 1), wxEXPAND);
    managementBoxSizer->Add(offsetLabel, wxGBPosition(1, 2), wxGBSpan(1, 1), wxALIGN_RIGHT | wxALIGN_CENTER_VERTICAL);
    managementBoxSizer->Add(offset, wxGBPosition(1, 3), wxGBSpan(1, 1), wxALIGN_RIGHT | wxALIGN_CENTER_VERTICAL);
    managementPaneSizer->Add(managementBox, wxGBPosition(1, 0), wxGBSpan(1, 2), wxEXPAND);
    managementPaneSizer->Add(managementBoxLine, wxGBPosition(2, 0), wxGBSpan(1, 2), wxEXPAND);

    managementPaneSizer->AddGrowableCol(1, 1);

    managementPaneSizer->Show(managementBox);
    managementPaneSizer->Show(managementBoxLine);

    managementBox->GetPane()->Layout();
}

void stUiFrame::setBeginnerManagementLayout() {
    managementPaneSizer->Hide(managementBox);
    managementPaneSizer->Detach(managementBox);
    managementPaneSizer->Hide(managementBoxLine);
    managementPaneSizer->Detach(managementBoxLine);

    managementBoxSizer->Detach(screenLabel);
    managementBoxSizer->Detach(screenSize);
    managementBoxSizer->Detach(offsetArrow);
    managementBoxSizer->Detach(offsetLabel);
    managementBoxSizer->Detach(offset);

    screenLabel->Reparent(managementPane);
    screenSize->Reparent(managementPane);
    offsetArrow->Reparent(managementPane);
    offsetLabel->Reparent(managementPane);
    offset->Reparent(managementPane);

    managementPaneSizer->Add(screenLabel, wxGBPosition(1, 0), wxGBSpan(1, 1), wxEXPAND);
    managementPaneSizer->Add(screenSize, wxGBPosition(1, 1), wxGBSpan(1, 3), wxEXPAND);
    managementPaneSizer->Add(offsetArrow, wxGBPosition(2, 0), wxGBSpan(1, 1), wxEXPAND);
    managementPaneSizer->Add(offsetLabel, wxGBPosition(2, 2), wxGBSpan(1, 1), wxALIGN_RIGHT | wxALIGN_CENTER_VERTICAL);
    managementPaneSizer->Add(offset, wxGBPosition(2, 3), wxGBSpan(1, 1), wxALIGN_RIGHT | wxALIGN_CENTER_VERTICAL);

    managementPaneSizer->RemoveGrowableCol(1);

    managementPaneSizer->Show(screenLabel);
    managementPaneSizer->Show(screenSize);
    managementPaneSizer->Show(offsetArrow);
    managementPaneSizer->Show(offsetLabel);
    managementPaneSizer->Show(offset);
}

wxCollapsiblePane* stUiFrame::createconvbox(wxPanel* parent) {
    wxCollapsiblePane *pane = new wxCollapsiblePane(parent, wxID_ANY, L"Options");

    Connect(wxEVT_COMMAND_COLLPANE_CHANGED, reinterpret_cast<wxObjectEventFunction> (&stUiFrame::OnPaneChanged), NULL, this);

    pane->GetPane()->SetFont(wxFont(10, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL));
    pane->SetBackgroundColour(wxColour(L"#5b3c3c"));
    pane->GetPane()->SetBackgroundColour(wxColour(L"#5b3c3c"));
    pane->GetPane()->SetForegroundColour(wxColour(L"#c7c7c7"));

    convLocator = new wxRadioButton(pane->GetPane(), ID_ConvLocator, L"", wxDefaultPosition, wxDefaultSize, wxRB_GROUP);
    AddAnnotation(convLocator, L"Use locator to control plane's position");
    convManual = new wxRadioButton(pane->GetPane(), ID_ConvManual, L"");
    AddAnnotation(convManual, L"Use manual value to control plane's distance");

    stLogo* locatorLabel = new stLogo(pane->GetPane(), wxID_ANY, L"use_locator_red.BMP");

    stLogo* manualLabel = new stLogo(pane->GetPane(), wxID_ANY, L"manual_value_red.BMP");

    stButton* select = new stButton(pane->GetPane(), ID_SelectConv, L"select_locator.BMP");
    AddAnnotation(select, L"Select locator in viewport");
    stButton* snap = new stButton(pane->GetPane(), ID_SnapConv, L"snap_to_object.BMP");
    AddAnnotation(snap, L"Snap locator to the selected object");
    stButton* center = new stButton(pane->GetPane(), ID_CenterConv, L"center_locator.BMP");
    AddAnnotation(center, L"Move locator to the camera axis");

    stLogo* shiftLabel = new stLogo(pane->GetPane(), wxID_ANY, L"txt_offset_red.BMP");

    convShift = new stValueCtrl(pane->GetPane(), wxID_ANY);
    AddAnnotation(convShift, L"Shift from the locator");

    stButton* left = new stButton(pane->GetPane(), ID_LeftConv, L"arrow_L.BMP");
    left->SetBackgroundColour(wxColour(L"#5b3c3c"));
    AddAnnotation(left, L"Copy Manual Distance to Locator Distance");
    stButton* right = new stButton(pane->GetPane(), ID_RightConv, L"arrow_R.BMP");
    right->SetBackgroundColour(wxColour(L"#5b3c3c"));
    AddAnnotation(right, L"Copy Locator Distance to Manual Distance");

    stLogo* transLabel = new stLogo(pane->GetPane(), wxID_ANY, L"txt_transfert_value_red.BMP");

    convEdit = new stValueCtrl(pane->GetPane(), wxID_ANY, false, 0.);
    AddAnnotation(convEdit, L"Manual Convergence Plane distance");

    wxGridBagSizer *sizer = new wxGridBagSizer(10, 10);
    convBoxSizer = sizer;

    sizer->Add(locatorLabel, wxGBPosition(0, 0), wxGBSpan(1, 2), wxALIGN_RIGHT | wxALIGN_CENTER_VERTICAL);
    sizer->Add(convLocator, wxGBPosition(0, 2), wxGBSpan(1, 1), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);

    /*SEP*/

    sizer->Add(convManual, wxGBPosition(0, 4), wxGBSpan(1, 1), wxALIGN_RIGHT | wxALIGN_CENTER_VERTICAL);
    sizer->Add(manualLabel, wxGBPosition(0, 5), wxGBSpan(1, 2), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);

    wxBoxSizer *buttonSizer = new wxBoxSizer(wxVERTICAL);
    buttonSizer->Add(select, 0, wxALIGN_CENTER_HORIZONTAL | wxALIGN_CENTER_VERTICAL | wxEXPAND);
    buttonSizer->AddSpacer(5);
    buttonSizer->Add(snap, 0, wxALIGN_CENTER_HORIZONTAL | wxALIGN_CENTER_VERTICAL | wxEXPAND);
    buttonSizer->AddSpacer(5);
    buttonSizer->Add(center, 0, wxALIGN_CENTER_HORIZONTAL | wxALIGN_CENTER_VERTICAL | wxEXPAND);
    sizer->Add(buttonSizer, wxGBPosition(1, 0), wxGBSpan(3, 2), wxALIGN_RIGHT | wxALIGN_CENTER_VERTICAL);

    wxBoxSizer *middleSizer = new wxBoxSizer(wxVERTICAL);
    middleSizer->Add(right, 0, wxALIGN_CENTER_HORIZONTAL | wxALIGN_CENTER_VERTICAL);
    middleSizer->AddSpacer(5);
    middleSizer->Add(left, 0, wxALIGN_CENTER_HORIZONTAL | wxALIGN_CENTER_VERTICAL);
    middleSizer->Add(transLabel, 0, wxALIGN_CENTER_HORIZONTAL | wxALIGN_CENTER_VERTICAL | wxEXPAND);
    sizer->Add(middleSizer, wxGBPosition(1, 3), wxGBSpan(4, 1), wxALIGN_CENTER_HORIZONTAL | wxALIGN_CENTER_VERTICAL);

    sizer->Add(convEdit, wxGBPosition(1, 5), wxGBSpan(3, 1), wxALIGN_CENTER_HORIZONTAL | wxALIGN_CENTER_VERTICAL);

    sizer->Add(shiftLabel, wxGBPosition(4, 0), wxGBSpan(1, 1), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);
    sizer->Add(convShift, wxGBPosition(4, 1), wxGBSpan(1, 1), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);

    sizer->AddGrowableCol(2, 1);
    sizer->AddGrowableCol(4, 1);

    pane->GetPane()->SetSizer(sizer);
    sizer->SetSizeHints(pane->GetPane());

    return pane;
}

wxCollapsiblePane* stUiFrame::createfarbox(wxPanel* parent) {
    wxCollapsiblePane *pane = new wxCollapsiblePane(parent, wxID_ANY, L"Options");
    pane->GetPane()->SetFont(wxFont(10, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL));
    pane->SetBackgroundColour(wxColour(L"#3f513f"));
    pane->GetPane()->SetBackgroundColour(wxColour(L"#3f513f"));
    pane->GetPane()->SetForegroundColour(wxColour(L"#c7c7c7"));

    farLocator = new wxRadioButton(pane->GetPane(), ID_FarLocator, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxRB_GROUP);
    AddAnnotation(farLocator, L"Use locator to control plane's position");
    farManual = new wxRadioButton(pane->GetPane(), ID_FarManual, wxEmptyString);
    AddAnnotation(farManual, L"Use manual value to control plane's distance");

    stLogo* locatorLabel = new stLogo(pane->GetPane(), wxID_ANY, L"use_locator_green.BMP");

    stLogo* manualLabel = new stLogo(pane->GetPane(), wxID_ANY, L"manual_value_green.BMP");

    stButton* select = new stButton(pane->GetPane(), ID_SelectFar, L"select_locator.BMP");
    AddAnnotation(select, L"Select locator in viewport");
    stButton* snap = new stButton(pane->GetPane(), ID_SnapFar, L"snap_to_object.BMP");
    AddAnnotation(snap, L"Snap locator to the selected object");
    stButton* center = new stButton(pane->GetPane(), ID_CenterFar, L"center_locator.BMP");
    AddAnnotation(center, L"Move locator to the camera axis");

    stLogo* shiftLabel = new stLogo(pane->GetPane(), wxID_ANY, L"txt_offset_green.BMP");

    farShift = new stValueCtrl(pane->GetPane(), wxID_ANY);
    AddAnnotation(farShift, L"Shift from the locator");

    stButton* left = new stButton(pane->GetPane(), ID_LeftFar, L"arrow_L.BMP");
    left->SetBackgroundColour(wxColour(L"#3f513f"));
    AddAnnotation(left, L"Copy Manual Distance to Locator Distance");
    stButton* right = new stButton(pane->GetPane(), ID_RightFar, L"arrow_R.BMP");
    right->SetBackgroundColour(wxColour(L"#3f513f"));
    AddAnnotation(right, L"Copy Locator Distance to Manual Distance");


    stLogo* transLabel = new stLogo(pane->GetPane(), wxID_ANY, L"txt_transfert_value_green.BMP");

    farEdit = new stValueCtrl(pane->GetPane(), wxID_ANY, false, 0.);
    AddAnnotation(farEdit, L"Manual Far Plane distance");

    wxGridBagSizer *sizer = new wxGridBagSizer(10, 10);
    farBoxSizer = sizer;

    sizer->Add(locatorLabel, wxGBPosition(0, 0), wxGBSpan(1, 2), wxALIGN_RIGHT | wxALIGN_CENTER_VERTICAL);
    sizer->Add(farLocator, wxGBPosition(0, 2), wxGBSpan(1, 1), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);

    /*SEP*/

    sizer->Add(farManual, wxGBPosition(0, 4), wxGBSpan(1, 1), wxALIGN_RIGHT | wxALIGN_CENTER_VERTICAL);
    sizer->Add(manualLabel, wxGBPosition(0, 5), wxGBSpan(1, 2), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);

    wxBoxSizer *buttonSizer = new wxBoxSizer(wxVERTICAL);
    buttonSizer->Add(select, 0, wxALIGN_CENTER_HORIZONTAL | wxALIGN_CENTER_VERTICAL | wxEXPAND);
    buttonSizer->AddSpacer(5);
    buttonSizer->Add(snap, 0, wxALIGN_CENTER_HORIZONTAL | wxALIGN_CENTER_VERTICAL | wxEXPAND);
    buttonSizer->AddSpacer(5);
    buttonSizer->Add(center, 0, wxALIGN_CENTER_HORIZONTAL | wxALIGN_CENTER_VERTICAL | wxEXPAND);
    sizer->Add(buttonSizer, wxGBPosition(1, 0), wxGBSpan(3, 2), wxALIGN_RIGHT | wxALIGN_CENTER_VERTICAL);

    wxBoxSizer *middleSizer = new wxBoxSizer(wxVERTICAL);
    middleSizer->Add(right, 0, wxALIGN_CENTER_HORIZONTAL | wxALIGN_CENTER_VERTICAL);
    middleSizer->AddSpacer(5);
    middleSizer->Add(left, 0, wxALIGN_CENTER_HORIZONTAL | wxALIGN_CENTER_VERTICAL);
    middleSizer->Add(transLabel, 0, wxALIGN_CENTER_HORIZONTAL | wxALIGN_CENTER_VERTICAL | wxEXPAND);
    sizer->Add(middleSizer, wxGBPosition(1, 3), wxGBSpan(4, 1), wxALIGN_CENTER_HORIZONTAL | wxALIGN_CENTER_VERTICAL);

    sizer->Add(farEdit, wxGBPosition(1, 5), wxGBSpan(3, 1), wxALIGN_CENTER_HORIZONTAL | wxALIGN_CENTER_VERTICAL);

    sizer->Add(shiftLabel, wxGBPosition(4, 0), wxGBSpan(1, 1), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);
    sizer->Add(farShift, wxGBPosition(4, 1), wxGBSpan(1, 1), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);

    sizer->AddGrowableCol(2, 1);
    sizer->AddGrowableCol(4, 1);

    pane->GetPane()->SetSizer(sizer);
    sizer->SetSizeHints(pane->GetPane());
    return pane;
}

wxCollapsiblePane* stUiFrame::createnearbox(wxPanel* parent) {
    wxCollapsiblePane *pane = new wxCollapsiblePane(parent, wxID_ANY, L"Options");
    pane->GetPane()->SetFont(wxFont(10, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL));
    pane->SetBackgroundColour(wxColour(L"#41414a"));
    pane->GetPane()->SetBackgroundColour(wxColour(L"#41414a"));
    pane->GetPane()->SetForegroundColour(wxColour(L"#c7c7c7"));

    nearLocator = new wxRadioButton(pane->GetPane(), ID_NearLocator, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxRB_GROUP);
    AddAnnotation(nearLocator, L"Use locator to control plane's position");
    nearManual = new wxRadioButton(pane->GetPane(), ID_NearManual, wxEmptyString);
    AddAnnotation(nearManual, L"Use manual value to control plane's distance");

    stLogo* locatorLabel = new stLogo(pane->GetPane(), wxID_ANY, L"use_locator_blue.BMP");

    stLogo* manualLabel = new stLogo(pane->GetPane(), wxID_ANY, L"manual_value_blue.BMP");

    stButton* select = new stButton(pane->GetPane(), ID_SelectNear, L"select_locator.BMP");
    AddAnnotation(select, L"Select locator in viewport");
    stButton* snap = new stButton(pane->GetPane(), ID_SnapNear, L"snap_to_object.BMP");
    AddAnnotation(snap, L"Snap locator to the selected object");
    stButton* center = new stButton(pane->GetPane(), ID_CenterNear, L"center_locator.BMP");
    AddAnnotation(center, L"Move locator to the camera axis");

    stLogo* shiftLabel = new stLogo(pane->GetPane(), wxID_ANY, L"txt_offset_blue.BMP");

    nearShift = new stValueCtrl(pane->GetPane(), wxID_ANY);
    AddAnnotation(nearShift, L"Shift from the locator");

    stButton* left = new stButton(pane->GetPane(), ID_LeftNear, L"arrow_L.BMP");
    left->SetBackgroundColour(wxColour(L"#41414a"));
    AddAnnotation(left, L"Copy Manual Distance to Locator Distance");
    stButton* right = new stButton(pane->GetPane(), ID_RightNear, L"arrow_R.BMP");
    right->SetBackgroundColour(wxColour(L"#41414a"));
    AddAnnotation(right, L"Copy Locator Distance to Manual Distance");

    stLogo* transLabel = new stLogo(pane->GetPane(), wxID_ANY, L"txt_transfert_value_blue.BMP");

    nearEdit = new stValueCtrl(pane->GetPane(), wxID_ANY, false, 0.);
    AddAnnotation(nearEdit, L"Manual Near Plane distance");

    stLogo* nearLabel = new stLogo(pane->GetPane(), wxID_ANY, L"txt_near_objects_offset_blue.BMP");
    nearLabel->SetBackgroundColour(wxColour(L"#41414a"));

    nearOffset = new stValueCtrl(pane->GetPane(), wxID_ANY, false, 0., 10.);
    AddAnnotation(nearOffset, L"Max value for near objects' offset (in % of the display screen's width)");

    wxGridBagSizer *sizer = new wxGridBagSizer(10, 10);
    nearBoxSizer = sizer;

    sizer->Add(locatorLabel, wxGBPosition(0, 0), wxGBSpan(1, 2), wxALIGN_RIGHT | wxALIGN_CENTER_VERTICAL);
    sizer->Add(nearLocator, wxGBPosition(0, 2), wxGBSpan(1, 1), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);

    /*SEP*/

    sizer->Add(nearManual, wxGBPosition(0, 4), wxGBSpan(1, 1), wxALIGN_RIGHT | wxALIGN_CENTER_VERTICAL);
    sizer->Add(manualLabel, wxGBPosition(0, 5), wxGBSpan(1, 2), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);

    wxBoxSizer *buttonSizer = new wxBoxSizer(wxVERTICAL);
    buttonSizer->Add(select, 0, wxALIGN_CENTER_HORIZONTAL | wxALIGN_CENTER_VERTICAL | wxEXPAND);
    buttonSizer->AddSpacer(5);
    buttonSizer->Add(snap, 0, wxALIGN_CENTER_HORIZONTAL | wxALIGN_CENTER_VERTICAL | wxEXPAND);
    buttonSizer->AddSpacer(5);
    buttonSizer->Add(center, 0, wxALIGN_CENTER_HORIZONTAL | wxALIGN_CENTER_VERTICAL | wxEXPAND);
    sizer->Add(buttonSizer, wxGBPosition(1, 0), wxGBSpan(3, 2), wxALIGN_RIGHT | wxALIGN_CENTER_VERTICAL);

    wxBoxSizer *middleSizer = new wxBoxSizer(wxVERTICAL);
    middleSizer->Add(right, 0, wxALIGN_CENTER_HORIZONTAL | wxALIGN_CENTER_VERTICAL);
    middleSizer->AddSpacer(5);
    middleSizer->Add(left, 0, wxALIGN_CENTER_HORIZONTAL | wxALIGN_CENTER_VERTICAL);
    middleSizer->Add(transLabel, 0, wxALIGN_CENTER_HORIZONTAL | wxALIGN_CENTER_VERTICAL | wxEXPAND);
    sizer->Add(middleSizer, wxGBPosition(1, 3), wxGBSpan(4, 1), wxALIGN_CENTER_HORIZONTAL | wxALIGN_CENTER_VERTICAL);

    sizer->Add(nearEdit, wxGBPosition(1, 5), wxGBSpan(3, 1), wxALIGN_CENTER_HORIZONTAL | wxALIGN_CENTER_VERTICAL);

    sizer->Add(shiftLabel, wxGBPosition(4, 0), wxGBSpan(1, 1), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);
    sizer->Add(nearShift, wxGBPosition(4, 1), wxGBSpan(1, 1), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);

    sizer->Add(new wxStaticLine(parent, wxID_ANY, wxDefaultPosition, wxSize(1, 1)), wxGBPosition(5, 0), wxGBSpan(1, 7), wxEXPAND);

    wxBoxSizer *bottomSizer = new wxBoxSizer(wxHORIZONTAL);
    bottomSizer->Add(nearLabel, 0, wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL | wxEXPAND);
    bottomSizer->AddSpacer(5);
    bottomSizer->Add(nearOffset, 1, wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);
    sizer->Add(bottomSizer, wxGBPosition(6, 0), wxGBSpan(1, 6), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);

    sizer->AddGrowableCol(2, 1);
    sizer->AddGrowableCol(4, 1);

    pane->GetPane()->SetSizer(sizer);
    sizer->SetSizeHints(pane->GetPane());

    return pane;
}

wxCollapsiblePane* stUiFrame::createmanagementbox(wxPanel* parent) {
    wxCollapsiblePane *pane = new wxCollapsiblePane(parent, wxID_ANY, L"Options");
    pane->GetPane()->SetFont(wxFont(10, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL));
    pane->SetBackgroundColour(wxColour(L"#444444"));
    pane->GetPane()->SetBackgroundColour(wxColour(L"#444444"));
    pane->GetPane()->SetForegroundColour(wxColour(L"#c7c7c7"));

    offsetArrow = new stLogo(pane->GetPane(), wxID_ANY, L"fleche_offset.BMP");
    offsetLabel = new stLogo(pane->GetPane(), wxID_ANY, L"txt_offset_02.BMP");

    offset = new stValueCtrl(pane->GetPane(), wxID_ANY, false, 0., 10.);
    AddAnnotation(offset, L"Max value for Far objects' offset (in % of the display screen's width)");

    screenLabel = new stLogo(pane->GetPane(), wxID_ANY, L"txt_screen_size.BMP");

    screenSize = new wxChoice(pane->GetPane(), ID_Screen);
    screenSize->SetWindowStyle(wxCB_READONLY);
    screenSize->Insert(L"Computer Screen", 0);
    screenSize->Insert(L"HD TV", 1);
    screenSize->Insert(L"Classic Cinema (6m)", 2);
    screenSize->Insert(L"King Size Cinema (12m)", 3);
    screenSize->Insert(L"i-Max", 4);
    screenSize->Insert(L"Custom", 5);
    screenSize->SetSelection(0);
    AddAnnotation(screenSize, L"Choose the width of your display screen");

    stereoLabel = new stLogo(pane->GetPane(), wxID_ANY, L"txt_stereo_mode.BMP");

    stereoMode = new wxChoice(pane->GetPane(), ID_Stereo);
    stereoMode->SetWindowStyle(wxCB_READONLY);
    stereoMode->Insert(L"Parallel", 0);
    stereoMode->Insert(L"Converged", 1);
    stereoMode->SetSelection(0);
    AddAnnotation(stereoMode, L"Choose Parallel or Converged cameras");

    cameraLabel = new stLogo(pane->GetPane(), wxID_ANY, L"txt_camera_mode.BMP");

    cameraMode = new wxChoice(pane->GetPane(), ID_Camera);
    cameraMode->SetWindowStyle(wxCB_READONLY);
    cameraMode->Insert(L"Free", 0);
    cameraMode->Insert(L"Left Constraint", 1);
    cameraMode->Insert(L"Right Constraint", 2);
    cameraMode->SetSelection(0);
    AddAnnotation(cameraMode, L"Enable or disable constrained stereo cameras");

    /*angleLabel = new stLogo(pane->GetPane(), wxID_ANY, L"constraint_angle.BMP");

    angle = new stValueCtrl(pane->GetPane(), wxID_ANY);
    AddAnnotation(angle, L"Constraint angle value in constrained cameras mode");*/

    wxGridBagSizer *sizer = new wxGridBagSizer(10, 10);
    managementBoxSizer = sizer;

    sizer->Add(screenLabel, wxGBPosition(0, 0), wxGBSpan(1, 1), wxEXPAND);
    sizer->Add(screenSize, wxGBPosition(0, 1), wxGBSpan(1, 3), wxEXPAND);

    sizer->Add(offsetArrow, wxGBPosition(1, 0), wxGBSpan(1, 1), wxEXPAND);
    sizer->Add(offsetLabel, wxGBPosition(1, 2), wxGBSpan(1, 1), wxALIGN_RIGHT | wxALIGN_CENTER_VERTICAL);
    sizer->Add(offset, wxGBPosition(1, 3), wxGBSpan(1, 1), wxALIGN_RIGHT | wxALIGN_CENTER_VERTICAL);

    sizer->Add(stereoLabel, wxGBPosition(2, 0), wxGBSpan(1, 1), wxEXPAND);
    sizer->Add(stereoMode, wxGBPosition(2, 1), wxGBSpan(1, 3), wxEXPAND);

    sizer->Add(cameraLabel, wxGBPosition(3, 0), wxGBSpan(1, 1), wxEXPAND);
    sizer->Add(cameraMode, wxGBPosition(3, 1), wxGBSpan(1, 3), wxEXPAND);

    /*Angle de contrainte*/
    /*sizer->Add(angleLabel, wxGBPosition(4, 1), wxGBSpan(1, 1), wxEXPAND);
    sizer->Add(angle, wxGBPosition(4, 2), wxGBSpan(1, 1), wxALIGN_LEFT | wxALIGN_CENTER_VERTICAL);*/

    sizer->AddGrowableCol(1, 0);
    sizer->AddGrowableCol(4, 1);

    pane->GetPane()->SetSizer(sizer);
    sizer->SetSizeHints(pane->GetPane());

    return pane;
}

stUiFrame::stUiFrame()
: wxFrame(stApp::licensehandler, wxID_ANY, L"3D-SR1", wxDefaultPosition,
wxDefaultSize, wxSTAY_ON_TOP | wxDEFAULT_FRAME_STYLE),
_selected3DSR1Cam(L""), warningText(NULL), _selected3DSR1CamShape(L"") {
    stApp::frame = this;

    //SetBackgroundColour(wxColour(L"#444444"));
    SetForegroundColour(wxColour(L"#c7c7c7"));

    wxPanel *panel = new wxPanel(this);

    wxBoxSizer* menuSizer = createmenu(panel);

    notebook = createnotebook(panel);

    frameSizer = new wxBoxSizer(wxVERTICAL);
    frameSizer->Add(menuSizer, 0, wxEXPAND);
    frameSizer->Add(notebook, 1, wxEXPAND);
    panel->SetSizer(frameSizer);

    CreateStatusBar(1);
    wxString sceneName;
    maya_execute(L"getSceneName()", sceneName);

    if (sceneName == L"") {
        SetStatusText(L"3D-SR1", 0);
        SetTitle(L"3D-SR1");
    } else {
        SetStatusText(wxString::Format(L"3D-SR1 - %s", sceneName.c_str()), 0);
        SetTitle(wxString::Format(L"3D-SR1 - %s", sceneName.c_str()));
    }

    Layout();
    frameSizer->Fit(this);

    convBox->Expand();
    managementBox->Expand();

    animSizer->FitInside(animPane);

    updateCamList();
    updateSummary();

    /*Controls grisees par defaut*/
    stUiFrame::DisableRigSelection();

    /*Place la fenetre vers la droite de l'�cran*/
    Centre(wxVERTICAL);

    int screenWidth, screenHeight;
    ::wxDisplaySize(&screenWidth, &screenHeight);

    int frameWidth, frameHeight;
    GetSize(&frameWidth, &frameHeight);

    wxPoint framePos = GetPosition();
    framePos.x = screenWidth - frameWidth - 150;
    SetPosition(framePos);
}

void stUiFrame::AddAnnotation(wxWindow *wnd, wxString string) {
    annotations[wnd] = string;

    wnd->Connect(wnd->GetId(), wxEVT_ENTER_WINDOW, reinterpret_cast<wxObjectEventFunction> (&stUiFrame::OnMouseEnter), NULL, this);
    wnd->Connect(wnd->GetId(), wxEVT_LEAVE_WINDOW, reinterpret_cast<wxObjectEventFunction> (&stUiFrame::OnMouseLeave), NULL, this);
}

void stUiFrame::OnMouseEnter(wxMouseEvent& event) {
    SetStatusText(annotations[reinterpret_cast<wxWindow *> (event.GetEventObject())], 0);
    event.Skip();
}

void stUiFrame::OnMouseLeave(wxMouseEvent& event) {
    wxString sceneName;
    maya_execute(L"getSceneName()", sceneName);

    if (sceneName == L"") {
        SetStatusText(L"3D-SR1", 0);
        SetTitle(L"3D-SR1");
    } else {
        SetStatusText(wxString::Format(L"3D-SR1 - %s", sceneName.c_str()), 0);
        SetTitle(wxString::Format(L"3D-SR1 - %s", sceneName.c_str()));
    }

    event.Skip();
}

void stUiFrame::OnReduce(wxCommandEvent& WXUNUSED(event)) {
    if (reduce->GetMode()) {
        frameSizer->Hide(notebook);
        frameSizer->Fit(this);
        Layout();
    } else {
        frameSizer->Show(notebook);
        frameSizer->Fit(this);
        Layout();
    }

    reduce->SetMode(!reduce->GetMode());
}

void stUiFrame::OnBeginner(wxCommandEvent& WXUNUSED(event)) {
    if (beginner->GetMode()) {
        if (_selected3DSR1Cam != L"") {
            maya_async_execute(wxString::Format(L"cmds.setAttr(\"%s.ConvergencePlaneUseLocator\", 0)", _selected3DSR1Cam.c_str()).c_str());
            maya_async_execute(wxString::Format(L"cmds.setAttr(\"%s.FarPlaneUseLocator\", 0)", _selected3DSR1Cam.c_str()).c_str());
            maya_async_execute(wxString::Format(L"cmds.setAttr(\"%s.NearPlaneFrustum\", 0)", _selected3DSR1CamShape.c_str()).c_str());
            maya_async_execute(wxString::Format(L"cmds.setAttr(\"%s.NearPlaneUseSafeZone\", 0)", _selected3DSR1Cam.c_str()).c_str());
        }

        setBeginnerConvLayout();
        setBeginnerFarLayout();
        setBeginnerNearLayout();
        setBeginnerManagementLayout();
    } else {
        setExpertConvLayout();
        setExpertFarLayout();
        setExpertNearLayout();
        setExpertManagementLayout();
    }

    beginner->SetMode(!beginner->GetMode());

    managementPane->Layout();
    animPane->Layout();
    Layout();
    Refresh();
}

/*Evite les problemes de boutons qui se dessinent mal quand on redimensionne la fenetre*/
void stUiFrame::OnResize(wxSizeEvent& event) {
    Update();
    Refresh();

    event.Skip();
}

/*Permet de redimensionner le pane quand on expand on collapse une box*/
void stUiFrame::OnPaneChanged(wxCollapsiblePaneEvent &event) {
    animSizer->FitInside(animPane);


}

void stUiFrame::OnCreateClick(wxCommandEvent& event) {
    wxString camName;

    maya_execute(L"create_3DSR1rig()", camName);
    rigList->Append(camName.c_str());
    animList->Append(camName.c_str());
    renderList->Append(camName.c_str());

    rigList->SetSelection(rigList->GetCount() - 1, true);
    animList->SetSelection(animList->GetCount() - 1, true);
    renderList->SetSelection(renderList->GetCount() - 1, true);

    selectCamStereo(camName.c_str());
    updateCamList();
}

void stUiFrame::OnDeleteClick(wxCommandEvent& event) {
    if (rigList->GetCount()) {
        int sel = rigList->GetSelection();
        if (sel != -1) {
            _selected3DSR1Cam = rigList->GetString(sel);
            maya_execute(wxString::Format(L"delete_3DSR1rig(\"%s\")", _selected3DSR1Cam.c_str()).c_str());
            rigList->Delete(sel);
            animList->Delete(sel);
            renderList->Delete(sel);

            stUiFrame::DisableRigSelection();

            ProcessPendingEvents();
            stJobFarm::clearJobs();

            _selected3DSR1Cam = L"";
            _selected3DSR1CamShape = L"";

            //updateCamList();
        }
    }
}

void stUiFrame::OnUpdateClick(wxCommandEvent& event) {
    updateCamList();
}

void stUiFrame::OnOverscanChanged(wxCommandEvent& event) {
    if (overscan->GetValue()) {
        maya_async_execute(wxString::Format(L"cmds.setAttr(\"%s.displayResolution\", 1)", _selected3DSR1CamShape.c_str()).c_str());
        maya_async_execute(wxString::Format(L"cmds.setAttr(\"%s.overscan\", 1.3)", _selected3DSR1CamShape.c_str()).c_str());
    } else {
        maya_async_execute(wxString::Format(L"cmds.setAttr(\"%s.displayResolution\", 0)", _selected3DSR1CamShape.c_str()).c_str());
        maya_async_execute(wxString::Format(L"cmds.setAttr(\"%s.overscan\", 1.)", _selected3DSR1CamShape.c_str()).c_str());
    }
}

void stUiFrame::OnRenderClick(wxCommandEvent& event) {
    animButton->SetMode(!animButton->GetMode());
    renderButton->SetMode(!renderButton->GetMode());

    maya_async_execute(wxString::Format(L"cmds.setAttr(\"%s.AnimModeRenderMode\", %d)", _selected3DSR1Cam.c_str(), animButton->GetMode() ? 0 : 1).c_str());

    if (animButton->GetMode())
        maya_async_execute(L"delete3DSR1HUD()");
    else
        maya_async_execute(L"create3DSR1HUD()");

    updateSummary();
}

void stUiFrame::OnSelectClick(wxCommandEvent& event) {
    maya_async_execute(wxString::Format(L"cmds.select(\"%s\", replace=True)", animList->GetString(animList->GetSelection()).c_str()).c_str());
}

void stUiFrame::OnSelectLinkClick(wxCommandEvent& event) {
    maya_async_execute(wxString::Format(L"cmds.select(\"%s\", replace=True)", linkList->GetString(linkList->GetSelection()).c_str()).c_str());
}

void stUiFrame::OnAutoFar(wxCommandEvent& event) {
    maya_async_execute(wxString::Format(L"autoFarObjectsDistanceFn(\"%s\")", _selected3DSR1Cam.c_str()).c_str());
}

void stUiFrame::OnRigListClick(wxCommandEvent& event) {
    int sel = rigList->GetSelection();

    /*Si la cam selectionnne est differente de la derniere camera*/
    animList->SetSelection(sel);
    renderList->SetSelection(sel);

    selectCamStereo(rigList->GetString(sel));
}

void stUiFrame::OnAnimListClick(wxCommandEvent& event) {
    int sel = animList->GetSelection();

    /*Si la cam selectionnne est differente de la derniere camera*/
    rigList->SetSelection(sel);
    renderList->SetSelection(sel);

    selectCamStereo(animList->GetString(sel));
}

void stUiFrame::OnRenderListClick(wxCommandEvent& event) {
    int sel = renderList->GetSelection();

    rigList->SetSelection(sel);
    animList->SetSelection(sel);

    selectCamStereo(renderList->GetString(sel));
}

void stUiFrame::OnLinkListClick(wxCommandEvent& event) {
    wxString new_cam = linkList->GetStringSelection();

    if (_selected3DSR1Cam != L"" && new_cam != L"") {
        /*Si la cam selectionnne est differente de la derniere camera*/
        if (new_cam != _selectedRefCam) {
            if (new_cam == L"")
                new_cam = L"NONE";
            if (new_cam == L"NONE") {
                printf("disconnecting\n");
                maya_async_execute(wxString::Format(L"disconnect_stereo_from_ref(\"%ls\", \"%ls\")", _selected3DSR1Cam.c_str(), _selectedRefCam.c_str()).c_str());
            } else {
                printf("connecting\n");
                maya_async_execute(wxString::Format(L"connect_stereo_to_ref(\"%ls\", \"%ls\")", _selected3DSR1Cam.c_str(), new_cam.c_str()).c_str());
            }

            _selectedRefCam = new_cam.c_str();
            linkEdit->SetValue(_selectedRefCam.c_str());
        }

        updateSummary();
    }
}

void stUiFrame::OnNotebookChanged(wxNotebookEvent& event) {
    /*switch (event.GetSelection()) {
            case 1:
                    animButton->SetMode(true);
                    renderButton->SetMode(true);
                    break;
            case 2:
                    animButton->SetMode(false);
                    renderButton->SetMode(false);
                    break;
    }*/
}

void stUiFrame::OnScreenChanged(wxCommandEvent& event) {
    wxString selection = screenSize->GetStringSelection();

    if (selection == L"Custom") {
        offset->Enable();
    } else {
        offset->Disable();
        float value = 0.f;

        if (selection == L"Computer Screen") value = 2.f;

        if (selection == L"HD TV") value = 1.5f;

        if (selection == L"Classic Cinema (6m)") value = 1.f;

        if (selection == L"King Size Cinema (12m)") value = .5f;

        if (selection == L"i-Max") value = .2f;

        offset->SetValue(value);
        offset->setAttrValue(value);
    }

    updateSummary();
}

void stUiFrame::OnStereoChanged(wxCommandEvent& event) {
    wxString stereomode = stereoMode->GetStringSelection();

    if (stereomode == L"Converged")
        maya_execute(wxString::Format(L"cmds.setAttr(\"%s.StereoMode\", 0)", _selected3DSR1Cam.c_str()).c_str());

    if (stereomode == L"Parallel")
        maya_execute(wxString::Format(L"cmds.setAttr(\"%s.StereoMode\", 1)", _selected3DSR1Cam.c_str()).c_str());

    updateSummary();
}

void stUiFrame::OnCameraChanged(wxCommandEvent& event) {
    wxString cameramode = cameraMode->GetStringSelection();

    if (cameramode == L"Free")
        maya_execute(wxString::Format(L"cmds.setAttr(\"%s.CameraMode\", 0)", _selected3DSR1Cam.c_str()).c_str());

    if (cameramode == L"Left Constraint")
        maya_execute(wxString::Format(L"cmds.setAttr(\"%s.CameraMode\", 1)", _selected3DSR1Cam.c_str()).c_str());

    if (cameramode == L"Right Constraint")
        maya_execute(wxString::Format(L"cmds.setAttr(\"%s.CameraMode\", 2)", _selected3DSR1Cam.c_str()).c_str());

    updateSummary();
}

void stUiFrame::OnConvShowChanged(wxCommandEvent& event) {
    maya_async_execute(wxString::Format(L"cmds.setAttr(\"%s.zeroParallaxPlane\", %d)", _selected3DSR1CamShape.c_str(), convShow->GetValue() ? 1 : 0).c_str());
}

void stUiFrame::OnFarShowChanged(wxCommandEvent& event) {
    maya_async_execute(wxString::Format(L"cmds.setAttr(\"%s.FarPlaneFrustum\", %d)", _selected3DSR1CamShape.c_str(), farShow->GetValue() ? 1 : 0).c_str());
}

void stUiFrame::OnNearShowChanged(wxCommandEvent& event) {
    maya_async_execute(wxString::Format(L"cmds.setAttr(\"%s.NearPlaneFrustum\", %d)", _selected3DSR1CamShape.c_str(), nearShow->GetValue() ? 1 : 0).c_str());
}

void stUiFrame::OnConvLocatorChanged(wxCommandEvent& event) {
    maya_async_execute(wxString::Format(L"cmds.setAttr(\"%s.ConvergencePlaneUseLocator\", %d)", _selected3DSR1Cam.c_str(), convLocator->GetValue() ? 1 : 0).c_str());
}

void stUiFrame::OnFarLocatorChanged(wxCommandEvent& event) {
    maya_async_execute(wxString::Format(L"cmds.setAttr(\"%s.FarPlaneUseLocator\", %d)", _selected3DSR1Cam.c_str(), farLocator->GetValue() ? 1 : 0).c_str());
}

void stUiFrame::OnNearLocatorChanged(wxCommandEvent& event) {
    maya_async_execute(wxString::Format(L"cmds.setAttr(\"%s.NearPlaneUseLocator \", %d)", _selected3DSR1Cam.c_str(), nearLocator->GetValue() ? 1 : 0).c_str());
}

void stUiFrame::OnUseSafe(wxCommandEvent& event) {
    maya_async_execute(wxString::Format(L"cmds.setAttr(\"%s.NearPlaneUseSafeZone\", %d)", _selected3DSR1Cam.c_str(), nearUse->GetValue() ? 1 : 0).c_str());
}

void stUiFrame::OnJob(wxCommandEvent& event) {
    reinterpret_cast<stJobListener *> (event.GetClientData())->OnEvent();
}

void stUiFrame::selectCamStereo(const wxString &new_cam) {
    if (new_cam != _selected3DSR1Cam && new_cam != L"") {
        /*Detruit tous les jobs precedents*/
        ProcessPendingEvents();
        stJobFarm::clearJobs();
        attrCache::getInstance()->clear();

        stUiFrame::DisableRigSelection();

        /*Cache les plane de la camera actuelle*/
        if (_selected3DSR1CamShape != L"") {
            maya_execute(wxString::Format(L"cmds.setAttr(\"%s.zeroParallaxPlane\", 0)", _selected3DSR1CamShape.c_str()).c_str());
            maya_execute(wxString::Format(L"cmds.setAttr(\"%s.FarPlaneFrustum\", 0)", _selected3DSR1CamShape.c_str()).c_str());
            maya_execute(wxString::Format(L"cmds.setAttr(\"%s.NearPlaneFrustum\", 0)", _selected3DSR1CamShape.c_str()).c_str());
        }

        _selected3DSR1Cam = new_cam;

        maya_execute(wxString::Format(L"get_camera_shapeNode(\"%s\")", _selected3DSR1Cam.c_str()).c_str(), _selected3DSR1CamShape);

        maya_execute(wxString::Format(L"get_ZPP_locator(\"%s\")", _selected3DSR1Cam.c_str()).c_str(), _selected3DSR1ZPPLocator);

        maya_execute(wxString::Format(L"get_FOP_locator(\"%s\")", _selected3DSR1Cam.c_str()).c_str(), _selected3DSR1FOPLocator);

        maya_execute(wxString::Format(L"get_NOP_locator(\"%s\")", _selected3DSR1Cam.c_str()).c_str(), _selected3DSR1NOPLocator);

        wxString selected3DSR1Node;
        maya_execute(wxString::Format(L"get_st3DSR1Node(\"%s\")", _selected3DSR1Cam.c_str()).c_str(), selected3DSR1Node);

        maya_execute(wxString::Format(L"get_selected_Ref(\"%s\")", _selected3DSR1Cam.c_str()).c_str(), _selectedRefCam);
        linkList->SetStringSelection(_selectedRefCam.c_str());

        linkEdit->SetValue(_selectedRefCam.c_str());

        /*Affiche le ZPP de la nouvelle camera*/
        maya_execute(wxString::Format(L"cmds.setAttr(\"%s.zeroParallaxPlane\", 1)", _selected3DSR1CamShape.c_str()).c_str());

        float tempValue;

        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.displayResolution\")", _selected3DSR1CamShape.c_str()).c_str(), tempValue);
        overscan->SetValue(tempValue == 1.f);
        stJobFarm::addJob(wxString(_selected3DSR1CamShape.c_str()) + L".displayResolution", L"overscanChanged", boost::shared_ptr<stJobListener > (new checkboxListener(overscan)));


        //ZPP


        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.zeroParallaxPlane\")", _selected3DSR1CamShape.c_str()).c_str(), tempValue);
        convShow->SetValue(tempValue == 1.f);
        stJobFarm::addJob(wxString(_selected3DSR1CamShape.c_str()) + L".zeroParallaxPlane", L"showZPPChanged", boost::shared_ptr<stJobListener > (new checkboxListener(convShow)));

        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.output22\")", selected3DSR1Node.c_str()).c_str(), tempValue);
        convValue->setAttr(wxString(selected3DSR1Node.c_str()) + L".output22");
        convValue->SetValue(tempValue);
        stJobFarm::addJob(wxString(selected3DSR1Node.c_str()) + L".output22", L"valueZPPChanged", boost::shared_ptr<stJobListener > (new valueListener(convValue)));

        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.ConvergencePlaneUseLocator\")", _selected3DSR1Cam.c_str()).c_str(), tempValue);
        convLocator->SetValue(tempValue == 1.f);
        convManual->SetValue(tempValue != 1.f);
        stJobFarm::addJob(_selected3DSR1Cam + L".ConvergencePlaneUseLocator", L"locatorZPPChanged", boost::shared_ptr<stJobListener > (new radioListener(convLocator, convManual)));

        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.ConvergencePlaneManualValue\")", _selected3DSR1Cam.c_str()).c_str(), tempValue);
        convEdit->setAttr(_selected3DSR1Cam + L".ConvergencePlaneManualValue");
        convEdit->SetValue(tempValue);
        stJobFarm::addJob(_selected3DSR1Cam + L".ConvergencePlaneManualValue", L"manualZPPChanged", boost::shared_ptr<stJobListener > (new valueListener(convEdit)));

        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.ConvergencePlaneShift\")", _selected3DSR1Cam.c_str()).c_str(), tempValue);
        convShift->setAttr(_selected3DSR1Cam + L".ConvergencePlaneShift");
        convShift->SetValue(tempValue);
        stJobFarm::addJob(_selected3DSR1Cam + L".ConvergencePlaneShift", L"shiftZPPChanged", boost::shared_ptr<stJobListener > (new valueListener(convShift)));


        //FOP

        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.FarPlaneFrustum\")", _selected3DSR1CamShape.c_str()).c_str(), tempValue);
        farShow->SetValue(tempValue == 1.f);
        stJobFarm::addJob(wxString(_selected3DSR1CamShape.c_str()) + L".FarPlaneFrustum", L"showFOPChanged", boost::shared_ptr<stJobListener > (new checkboxListener(farShow)));

        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.output23\")", selected3DSR1Node.c_str()).c_str(), tempValue);
        farValue->setAttr(wxString(selected3DSR1Node.c_str()) + L".output23");
        farValue->SetValue(tempValue);
        stJobFarm::addJob(wxString(selected3DSR1Node.c_str()) + L".output23", L"valueFOPChanged", boost::shared_ptr<stJobListener > (new valueListener(farValue)));

        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.FarPlaneUseLocator\")", _selected3DSR1Cam.c_str()).c_str(), tempValue);
        farLocator->SetValue(tempValue == 1.f);
        farManual->SetValue(tempValue != 1.f);
        stJobFarm::addJob(_selected3DSR1Cam + L".FarPlaneUseLocator", L"locatorFOPChanged", boost::shared_ptr<stJobListener > (new radioListener(farLocator, farManual)));

        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.FarPlaneManualValue\")", _selected3DSR1Cam.c_str()).c_str(), tempValue);
        farEdit->setAttr(_selected3DSR1Cam + L".FarPlaneManualValue");
        farEdit->SetValue(tempValue);
        stJobFarm::addJob(_selected3DSR1Cam + L".FarPlaneManualValue", L"manualFOPChanged", boost::shared_ptr<stJobListener > (new valueListener(farEdit)));

        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.FarPlaneShift\")", _selected3DSR1Cam.c_str()).c_str(), tempValue);
        farShift->setAttr(_selected3DSR1Cam + L".FarPlaneShift");
        farShift->SetValue(tempValue);
        stJobFarm::addJob(_selected3DSR1Cam + L".FarPlaneShift", L"FarPlaneShiftChanged", boost::shared_ptr<stJobListener > (new valueListener(farShift)));


        //NOP

        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.NearPlaneFrustum\")", _selected3DSR1CamShape.c_str()).c_str(), tempValue);
        nearShow->SetValue(tempValue == 1.f);
        stJobFarm::addJob(wxString(_selected3DSR1CamShape.c_str()) + L".NearPlaneFrustum", L"showNOPChanged", boost::shared_ptr<stJobListener > (new checkboxListener(nearShow)));

        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.NearPlaneUseSafeZone\")", _selected3DSR1Cam.c_str()).c_str(), tempValue);
        nearUse->SetValue(tempValue == 1.f);
        stJobFarm::addJob(_selected3DSR1Cam + L".NearPlaneUseSafeZone", L"useNOPChanged", boost::shared_ptr<stJobListener > (new checkboxListener(nearUse)));

        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.output24\")", selected3DSR1Node.c_str()).c_str(), tempValue);
        nearValue->setAttr(wxString(selected3DSR1Node.c_str()) + L".output24");
        nearValue->SetValue(tempValue);
        stJobFarm::addJob(wxString(selected3DSR1Node.c_str()) + L".output24", L"valueNOPChanged", boost::shared_ptr<stJobListener > (new valueListener(nearValue)));

        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.NearPlaneUseLocator \")", _selected3DSR1Cam.c_str()).c_str(), tempValue);
        nearLocator->SetValue(tempValue == 1.f);
        nearManual->SetValue(tempValue != 1.f);
        stJobFarm::addJob(_selected3DSR1Cam + L".NearPlaneUseLocator ", L"locatorNOPChanged", boost::shared_ptr<stJobListener > (new radioListener(nearLocator, nearManual)));

        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.NearPlaneManualValue\")", _selected3DSR1Cam.c_str()).c_str(), tempValue);
        nearEdit->setAttr(_selected3DSR1Cam + L".NearPlaneManualValue");
        nearEdit->SetValue(tempValue);
        stJobFarm::addJob(_selected3DSR1Cam + L".NearPlaneManualValue", L"manualNOPChanged", boost::shared_ptr<stJobListener > (new valueListener(nearEdit)));

        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.NearPlaneShift\")", _selected3DSR1Cam.c_str()).c_str(), tempValue);
        nearShift->setAttr(_selected3DSR1Cam + L".NearPlaneShift");
        nearShift->SetValue(tempValue);
        stJobFarm::addJob(_selected3DSR1Cam + L".NearPlaneShift", L"shiftNOPChanged", boost::shared_ptr<stJobListener > (new valueListener(nearShift)));

        /*NOP offset*/
        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.NearObjectsMaxOffset\")", _selected3DSR1Cam.c_str()).c_str(), tempValue);
        nearOffset->setAttr(_selected3DSR1Cam + L".NearObjectsMaxOffset");
        nearOffset->SetValue(tempValue);
        stJobFarm::addJob(_selected3DSR1Cam + L".NearObjectsMaxOffset", L"offsetNOPChanged", boost::shared_ptr<stJobListener > (new valueListener(nearOffset)));

        /*Angle de contrainte*/
        /*maya_execute(wxString::Format(L"cmds.getAttr(\"%s.ConstrainedCameraAngleValue\")", _selected3DSR1Cam.c_str()).c_str(), tempValue);
        angle->setAttr(_selected3DSR1Cam + L".ConstrainedCameraAngleValue");
        angle->SetValue(tempValue);
        stJobFarm::addJob(_selected3DSR1Cam + L".ConstrainedCameraAngleValue", L"angleChanged", boost::shared_ptr<stJobListener>(new valueListener(angle)));*/

        int renderUsingFilmTranslate;
        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.AnimModeRenderMode\")", _selected3DSR1Cam.c_str()).c_str(), renderUsingFilmTranslate);
        if (renderUsingFilmTranslate == 0) {
            animButton->SetMode(true);
            renderButton->SetMode(true);
        } else {
            animButton->SetMode(false);
            renderButton->SetMode(false);
        }

        float screensize;
        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.StereoManagementOffset\")", _selected3DSR1Cam.c_str()).c_str(), screensize);
        wxString screen = L"Custom";
        if (screensize == 2.f)
            screen = L"Computer Screen";
        if (screensize == 1.5f)
            screen = L"HD TV";
        if (screensize == 1.f)
            screen = L"Classic Cinema (6m)";
        if (screensize == 0.5f)
            screen = L"King Size Cinema (12m)";
        if (screensize == .2f)
            screen = L"i-Max";

        screenSize->SetStringSelection(screen);
        offset->setAttr(_selected3DSR1Cam + L".StereoManagementOffset");
        offset->SetValue(screensize);
        stJobFarm::addJob(_selected3DSR1Cam + L".StereoManagementOffset", L"offsetChanged", boost::shared_ptr<stJobListener > (new offsetListener(offset)));

        if (screen == L"Custom")
            offset->Enable();
        else
            offset->Disable();

        int stereomode;
        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.StereoMode\")", _selected3DSR1Cam.c_str()).c_str(), stereomode);

        if (stereomode == 0)
            stereoMode->SetStringSelection(L"Converged");
        else
            if (stereomode == 1)
            stereoMode->SetStringSelection(L"Parallel");

        int cameramode;
        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.CameraMode\")", _selected3DSR1Cam.c_str()).c_str(), cameramode);

        switch (cameramode) {
            case 0:
                cameraMode->SetStringSelection(L"Free");
                break;
            case 1:
                cameraMode->SetStringSelection(L"Left constraint");
                break;
            case 2:
                cameraMode->SetStringSelection(L"Right constraint");
                break;
        }

        /* Mise a jour du texte du summary */
        updateSummary();

        EnableRigSelection();

        renderPane->Layout();
        Layout();
    }
}

void stUiFrame::OnClose(wxCloseEvent& event) {
    ProcessPendingEvents();
    stJobFarm::clearJobs();

    stApp::frame = NULL;

    Destroy();
}

/*Rafrachi la fenetre du summary a chaque foit qu'u ndes attributs dedans change*/
void stUiFrame::updateSummary() {
    summaryEdit->Clear();

    if (_selected3DSR1Cam != L"") {
        summaryEdit->AppendText(_selected3DSR1Cam);
        summaryEdit->AppendText(L" :\n\n");

        summaryEdit->AppendText(animButton->GetMode() ? L"Animation Mode\n\n" : L"Render Mode\n\n");
        summaryEdit->AppendText(_selectedRefCam == L"NONE" ? L"Stereo Cam not connected to any Reference Camera\n\n" :
                wxString::Format(L"Stereo Cam is connected to :\n%s\n\n", _selectedRefCam.c_str()));

        summaryEdit->AppendText(wxString::Format(L"Screen Size : %s (offset = %.2f percent)\n\n", screenSize->GetStringSelection().c_str(), offset->GetValue()));
        summaryEdit->AppendText(wxString::Format(L"Stereo Mode : %s\n\n", stereoMode->GetStringSelection().c_str()));
        summaryEdit->AppendText(wxString::Format(L"Camera Mode : %s\n\n", cameraMode->GetStringSelection().c_str()));
    }

    if (_selected3DSR1Cam == L"") {
        if (warningText != NULL)
            warningText->ChangeValue(L"");
    } else {
        if (animButton->GetMode()) {
            warningText->ChangeValue(
                    L"You are currently using the ANIMATION MODE :\n\n"

                    L"ANIMATION MODE is designed for every stereo work within Maya before Mental-Ray's rendering processes.\n\n"

                    L"WARNING: in ANIMATION MODE, some final rendering processes (such as Bump-mapping) might not work properly\n"
                    L"=> Switching the button to RENDER MODE is strongly recommended before any render using Mental-Ray.\n\n"

                    L"(For more information about the ANIMATION MODE / RENDER MODE switcher, please refer to the user manual)");
        } else {
            warningText->ChangeValue(
                    L"You are currently using the RENDER MODE :\n\n"

                    L"WARNING: in RENDER MODE, the stereo display in Maya's viewport is no more accurate!\n\n"

                    L"RENDER MODE is specially designed to solve stereo rendering troubles within Mental-Ray\n"
                    L"=> please switch back to ANIMATION MODE for any other action but rendering with Mental-Ray.\n\n"

                    L"(For more information about the ANIMATION MODE / RENDER MODE switcher, please refer to the user manual)");
        }
    }
}

void stUiFrame::updateCamList() {
    std::vector<wxString> sr1_list;
    maya_execute(L"lister_cam_3DSR1()", sr1_list);

    rigList->Clear();
    animList->Clear();
    renderList->Clear();

    for (size_t i = 0; i < sr1_list.size(); i++) {
        rigList->Append(sr1_list[i].c_str());
        animList->Append(sr1_list[i].c_str());
        renderList->Append(sr1_list[i].c_str());
    }

    if (_selected3DSR1Cam != L"") {
        rigList->SetStringSelection(_selected3DSR1Cam);
        animList->SetStringSelection(_selected3DSR1Cam);
        renderList->SetStringSelection(_selected3DSR1Cam);

        selectCamStereo(_selected3DSR1Cam);
    }

    std::vector<wxString> ref_list;
    maya_execute(L"lister_cam_ref()", ref_list);

    linkList->Clear();
    for (size_t i = 0; i < ref_list.size(); i++) {
        linkList->Append(ref_list[i].c_str());
    }
    linkList->Append(L"NONE");

    if (_selectedRefCam != L"") {
        linkList->SetStringSelection(_selectedRefCam.c_str());
    }
}

void stUiFrame::transfert2Locator(wxString attr, wxString locator) {
    _selected3DSR1Cam = animList->GetStringSelection();

    if (_selected3DSR1Cam != L"") {
        float distance;
        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.%s\")", _selected3DSR1Cam.c_str(), attr.c_str()).c_str(), distance);

        Vector3d camPos;
        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.translateX\")", _selected3DSR1Cam.c_str()).c_str(), camPos.x());
        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.translateY\")", _selected3DSR1Cam.c_str()).c_str(), camPos.y());
        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.translateZ\")", _selected3DSR1Cam.c_str()).c_str(), camPos.z());

        Vector3d camRot;
        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.rotateX\")", _selected3DSR1Cam.c_str()).c_str(), camRot.x());
        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.rotateY\")", _selected3DSR1Cam.c_str()).c_str(), camRot.y());
        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.rotateZ\")", _selected3DSR1Cam.c_str()).c_str(), camRot.z());

        Vector3d camVectX = Vector3d(0.f, 0.f, -1.f).rotateX(camRot.x());
        Vector3d camVectY = camVectX.rotateY(camRot.y());
        Vector3d camVectZ = camVectY.rotateZ(camRot.z());

        Vector3d camVect = camVectZ.normalize();

        float shift;
        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.ConvergencePlaneShift\")", _selected3DSR1Cam.c_str()).c_str(), shift);

        Vector3d newLocatorPos = camPos + (camVect * (distance - shift));

        maya_execute(wxString::Format(L"cmds.setAttr(\"%s.translateX\", %f)", locator.c_str(), newLocatorPos.x()).c_str());
        maya_execute(wxString::Format(L"cmds.setAttr(\"%s.translateY\", %f)", locator.c_str(), newLocatorPos.y()).c_str());
        maya_execute(wxString::Format(L"cmds.setAttr(\"%s.translateZ\", %f)", locator.c_str(), newLocatorPos.z()).c_str());
    }
}

void stUiFrame::transfert2Manual(wxString attr, wxString locator) {
    _selected3DSR1Cam = animList->GetStringSelection();

    if (_selected3DSR1Cam != L"") {
        Vector3d locatorPos;
        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.translateX\")", locator.c_str()).c_str(), locatorPos.x());
        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.translateY\")", locator.c_str()).c_str(), locatorPos.y());
        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.translateZ\")", locator.c_str()).c_str(), locatorPos.z());

        Vector3d camPos;
        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.translateX\")", _selected3DSR1Cam.c_str()).c_str(), camPos.x());
        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.translateY\")", _selected3DSR1Cam.c_str()).c_str(), camPos.y());
        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.translateZ\")", _selected3DSR1Cam.c_str()).c_str(), camPos.z());

        Vector3d camRot;
        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.rotateX\")", _selected3DSR1Cam.c_str()).c_str(), camRot.x());
        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.rotateY\")", _selected3DSR1Cam.c_str()).c_str(), camRot.y());
        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.rotateZ\")", _selected3DSR1Cam.c_str()).c_str(), camRot.z());

        Vector3d camVectX = Vector3d(0.f, 0.f, -1.f).rotateX(camRot.x());
        Vector3d camVectY = camVectX.rotateY(camRot.y());
        Vector3d camVectZ = camVectY.rotateZ(camRot.z());

        Vector3d camVect = camVectZ.normalize();

        float projectionLocator = camVect * (locatorPos - camPos);

        float shift;
        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.ConvergencePlaneShift\")", _selected3DSR1Cam.c_str()).c_str(), shift);

        maya_execute(wxString::Format(L"cmds.setAttr(\"%s.%s\", %f)", _selected3DSR1Cam.c_str(), attr.c_str(), projectionLocator + shift).c_str());
    }
}

void stUiFrame::EnableRigSelection() {
    rigList->Enable();
    animList->Enable();
    renderList->Enable();
    linkList->Enable();
    deleteButton->Enable();
    animButton->Enable();
    renderButton->Enable();
    selectButton->Enable();
    selectRefButton->Enable();
    overscan->Enable();
    linkList->Enable();
    linkEdit->Enable();
    convPane->Enable();
    farPane->Enable();
    nearPane->Enable();
    managementPane->Enable();
}

void stUiFrame::DisableRigSelection() {
    if (rigList->GetSelection() != wxNOT_FOUND) {
        rigList->Disable();
        animList->Disable();
        renderList->Disable();
    } else {
        rigList->Enable();
        animList->Enable();
        renderList->Enable();
    }

    linkList->Disable();
    deleteButton->Disable();
    animButton->Disable();
    renderButton->Disable();
    selectButton->Disable();
    selectRefButton->Disable();
    overscan->Disable();
    linkList->Disable();
    linkEdit->Disable();
    convPane->Disable();
    farPane->Disable();
    nearPane->Disable();
    managementPane->Disable();
}
