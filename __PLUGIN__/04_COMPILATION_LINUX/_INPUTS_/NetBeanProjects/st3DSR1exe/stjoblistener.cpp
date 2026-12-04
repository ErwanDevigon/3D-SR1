#include "stjoblistener.h"
#include "stwndid.h"
#include "stuiframe.h"
#include "stapp.h"

void stJobListener::SendEvent(float value) {
    _value = value;

    /*
    Creation de l'event de mise a jour du control, qui sera process par stuiframe
     */

    wxCommandEvent event(wxEVT_COMMAND_BUTTON_CLICKED, ID_Job);

    event.SetClientData(this);

    stApp::frame->GetEventHandler()->AddPendingEvent(event);
}

stJobListener::~stJobListener() {

}

checkboxListener::checkboxListener(wxCheckBox *box) : _box(box) {

}

void checkboxListener::OnEvent() {
    _box->SetValue(_value == 1.f);
}

valueListener::valueListener(stValueCtrl *valueCtrl) : _valueCtrl(valueCtrl) {

}

void valueListener::OnEvent() {
    if (!_valueCtrl->isBeingDragged())
        _valueCtrl->JobSetValue(_value);
}

offsetListener::offsetListener(stValueCtrl *valueCtrl) : _valueCtrl(valueCtrl) {

}

void offsetListener::OnEvent() {
    if (!_valueCtrl->isBeingDragged()) {
        _valueCtrl->SetValue(_value);
        stApp::frame->updateSummary();
    }
}

radioListener::radioListener(wxRadioButton *locator, wxRadioButton *manual) : _locator(locator), _manual(manual) {

}

void radioListener::OnEvent() {
    _locator->SetValue(_value == 1.f);
    _manual->SetValue(_value != 1.f);
}