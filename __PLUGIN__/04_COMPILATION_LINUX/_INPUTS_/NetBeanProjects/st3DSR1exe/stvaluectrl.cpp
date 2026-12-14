#include "stvaluectrl.h"
#include "stmayaexecute.h"
#include "attrCache.h"

BEGIN_EVENT_TABLE(stValueCtrl, wxTextCtrl)
EVT_MIDDLE_DOWN(stValueCtrl::OnMiddleDown)
END_EVENT_TABLE()

stValueCtrl::stValueCtrl(wxWindow *parent, wxWindowID id, bool readonly, float min, float max) :
_min(min), _max(max),
wxTextCtrl(parent, id, L"0.00", wxDefaultPosition, wxDefaultSize, wxTE_PROCESS_ENTER | (readonly ? wxTE_READONLY : 0)),
timer(this),
_isBeingDragged(false), _draggedValueChanged(false) {
    SetFont(wxFont(8, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL));
    SetForegroundColour(wxColour(L"#000000"));

    /*Creation menu*/
    popupMenu = new wxMenu(wxEmptyString);
    popupMenu->SetNextHandler(this->GetEventHandler());

    /*Creation boutons menu*/
    Connect(popupMenu->Append(wxID_ANY, L"Key Selected")->GetId(), wxEVT_COMMAND_MENU_SELECTED, reinterpret_cast<wxObjectEventFunction> (&stValueCtrl::OnKey));
    popupMenu->AppendSeparator();
    Connect(popupMenu->Append(wxID_ANY, L"Copy Selected")->GetId(), wxEVT_COMMAND_MENU_SELECTED, reinterpret_cast<wxObjectEventFunction> (&stValueCtrl::OnCopy));
    Connect(popupMenu->Append(wxID_ANY, L"Paste Selected")->GetId(), wxEVT_COMMAND_MENU_SELECTED, reinterpret_cast<wxObjectEventFunction> (&stValueCtrl::OnPaste));
    Connect(popupMenu->Append(wxID_ANY, L"Delete Selected")->GetId(), wxEVT_COMMAND_MENU_SELECTED, reinterpret_cast<wxObjectEventFunction> (&stValueCtrl::OnDelete));

    /*Events utilent pour le ctrl*/
    Connect(GetId(), wxEVT_COMMAND_TEXT_ENTER, reinterpret_cast<wxObjectEventFunction> (&stValueCtrl::OnChange));
    Connect(timer.GetId(), wxEVT_TIMER, reinterpret_cast<wxObjectEventFunction> (&stValueCtrl::OnTimer));
    Connect(GetId(), wxEVT_COMMAND_KILL_FOCUS, reinterpret_cast<wxObjectEventFunction> (&stValueCtrl::OnKillFocus));

    Connect(GetId(), wxEVT_CONTEXT_MENU, reinterpret_cast<wxObjectEventFunction> (&stValueCtrl::OnContextMenu));
}

wxSize stValueCtrl::DoGetBestSize() const {
    return wxSize(50, 20);
}

void stValueCtrl::SetValue(float value) {
    if (value >= _min && value <= _max) {
        wxTextCtrl::SetValue(wxString::Format(L"%.2f", value));
        //attrCache::getInstance()->update(_attr, value);
    }

    /*Re selectionne le text apres un changement*/
    SetSelection(-1, -1);
}

void stValueCtrl::JobSetValue(float value) {
    if (!isBeingDragged())
        SetValue(value);
    else {
        _lastDraggedValue = value;
        _draggedValueChanged = true;
    }
}

void stValueCtrl::ChangeValue(float value) {
    if (value >= _min && value <= _max) {
        wxTextCtrl::ChangeValue(wxString::Format(L"%.2f", value));
        //attrCache::getInstance()->update(_attr, value);
    }

    SetSelection(-1, -1);
}

float stValueCtrl::GetValue() {
    double result;
    wxTextCtrl::GetValue().ToDouble(&result);

    return static_cast<float> (result);
}

void stValueCtrl::OnMiddleDown(wxMouseEvent& WXUNUSED(event)) {
    SetFocus();

    if ((GetWindowStyle() & wxTE_READONLY) == 0) {
        _lastpos = ScreenToClient(wxGetMousePosition());
        _isBeingDragged = true;
        /*On demarre le timer des depalcment de la souris*/
        timer.Start(100);
    }
}

void stValueCtrl::OnChange(wxCommandEvent& event) {
    float value = GetValue();

    if (value >= _min && value <= _max) {
        setAttrValue(value);
    } else {
        if (value < _min)
            setAttrValue(_min);

        if (value > _max)
            setAttrValue(_max);
    }

    SetSelection(-1, -1);
}

/*Le timer replace la souris a sa position initiale a chaque tick et
ajoute un offset a la valeure actuelle en fonctio ndu deplacment qu'il y a eu*/
void stValueCtrl::OnTimer(wxTimerEvent& event) {
    if (!wxGetMouseState().MiddleIsDown()) {
        endDraggind();
    }

    ChangeValue(GetValue() + (ScreenToClient(wxGetMousePosition()).x - _lastpos.x) * .01f);
    setAttrValue(GetValue());
    //setAttrValue(GetValue() + (ScreenToClient(wxGetMousePosition()).x - _lastpos.x) * .01f);
    WarpPointer(_lastpos.x, _lastpos.y);
}

void stValueCtrl::OnKillFocus(wxCommandEvent& event) {
    endDraggind();
}

/*Sert a affecte l'attribut maya qu isera modifie par le control*/
wxString stValueCtrl::getAttr() const {
    return _attr;
}

void stValueCtrl::setAttr(wxString attr) {
    _attr = attr;
}

void stValueCtrl::setAttrValue(float value) {
    if (attrCache::getInstance()->shouldUpdate(_attr, value)) {
        maya_async_execute(wxString::Format(L"cmds.setAttr(\"%s\", %f)", _attr.c_str(), value).c_str());
        attrCache::getInstance()->update(_attr, value);
    }
}

void stValueCtrl::OnContextMenu(wxContextMenuEvent& WXUNUSED(event)) {
    /*Affiche le popup que si l'on est pas readonly*/
    if ((GetWindowStyle() & wxTE_READONLY) == 0)
        PopupMenu(popupMenu);
}

void stValueCtrl::OnKey(wxCommandEvent& event) {
    maya_async_execute(wxString::Format(L"cmds.setKeyframe(\"%s\")", _attr.c_str()).c_str());
}

void stValueCtrl::OnCopy(wxCommandEvent& event) {
    maya_async_execute(wxString::Format(
            L"cmds.copyKey(\"%s\", f=(), t=(cmds.currentTime( query=True ),cmds.currentTime( query=True )))",
            _attr.c_str()).c_str());
}

void stValueCtrl::OnPaste(wxCommandEvent& event) {
    maya_async_execute(wxString::Format(
            L"cmds.pasteKey(\"%s\", t=(cmds.currentTime( query=True ),cmds.currentTime( query=True )))",
            _attr.c_str()).c_str());
}

void stValueCtrl::OnDelete(wxCommandEvent& event) {
    maya_async_execute(wxString::Format(L"cmds.cutKey(\"%s\", clear=True, f=(), t=())", _attr.c_str()).c_str());
}

bool stValueCtrl::isBeingDragged() const {
    return _isBeingDragged;
}

void stValueCtrl::endDraggind() {
    _isBeingDragged = false;
    timer.Stop();

    if (_draggedValueChanged) {
        SetValue(_lastDraggedValue);
        _draggedValueChanged = false;
    }
}
