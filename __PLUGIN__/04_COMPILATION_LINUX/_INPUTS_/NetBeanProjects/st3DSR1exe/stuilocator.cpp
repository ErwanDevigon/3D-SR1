#include "stuiframe.h"
#include "stmayaexecute.h"
#include "vector3d.h"

void stUiFrame::OnSelectConvClick(wxCommandEvent& event) {
    maya_async_execute(wxString::Format(L"cmds.select(\"%s\", replace=True)", _selected3DSR1ZPPLocator.c_str()).c_str());
}

void stUiFrame::OnSnapConvClick(wxCommandEvent& event) {
    _selected3DSR1Cam = animList->GetStringSelection();

    if (_selected3DSR1Cam != L"") {
        std::vector<wxString> currentSelection;
        maya_execute(L"cmds.ls(selection=True)", currentSelection);

        if (currentSelection.size() >= 1) {
            //maya_execute(wxString::Format(L"cmds.select(%d)", currentSelection[0]).c_str());
            maya_execute(wxString::Format(L"cmds.select(\"%s\",  addFirst=True)", _selected3DSR1ZPPLocator.c_str()).c_str());
            maya_execute(wxString::Format(L"cmds.align(x = 'mid', y = 'mid', z = 'mid', alignToLead = True)").c_str());
        }
    }
}

void stUiFrame::OnCenterConvClick(wxCommandEvent& event) {
    _selected3DSR1Cam = animList->GetStringSelection();

    if (_selected3DSR1Cam != L"") {
        /*locatorPos= cmds.getAttr(selectedLocator+".translate")[0] #tuple
        CamPos= cmds.getAttr(_selected3DSR1Cam+".translate")[0] #tuple
        CamRot= cmds.getAttr(_selected3DSR1Cam+".rotate")[0] #tuple
        CamVectX = rotation([0,0,-1],"X", CamRot[0])
        CamVectY = rotation(CamVectX,"Y", CamRot[1])
        CamVectZ = rotation(CamVectY,"Z", CamRot[2])
        CamVect = normerVecteur(CamVectZ)
        projectionLocator = dotProduct(CamVect , subVecteur(locatorPos , CamPos) )
        newLocatorPos = addVecteur(CamPos, multVecteur(CamVect, projectionLocator))
        cmds.setAttr (selectedLocator+".translate", newLocatorPos[0],newLocatorPos[1],newLocatorPos[2] )*/

        Vector3d locatorPos;
        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.translateX\")", _selected3DSR1ZPPLocator.c_str()).c_str(), locatorPos.x());
        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.translateY\")", _selected3DSR1ZPPLocator.c_str()).c_str(), locatorPos.y());
        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.translateZ\")", _selected3DSR1ZPPLocator.c_str()).c_str(), locatorPos.z());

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

        Vector3d newLocatorPos = camPos + (camVect * projectionLocator);

        maya_execute(wxString::Format(L"cmds.setAttr(\"%s.translateX\", %f)", _selected3DSR1ZPPLocator.c_str(), newLocatorPos.x()).c_str());
        maya_execute(wxString::Format(L"cmds.setAttr(\"%s.translateY\", %f)", _selected3DSR1ZPPLocator.c_str(), newLocatorPos.y()).c_str());
        maya_execute(wxString::Format(L"cmds.setAttr(\"%s.translateZ\", %f)", _selected3DSR1ZPPLocator.c_str(), newLocatorPos.z()).c_str());
    }
}

void stUiFrame::OnSelectFarClick(wxCommandEvent& event) {
    maya_execute(wxString::Format(L"cmds.select(\"%s\", replace=True)", _selected3DSR1FOPLocator.c_str()).c_str());
}

void stUiFrame::OnSnapFarClick(wxCommandEvent& event) {
    _selected3DSR1Cam = animList->GetStringSelection();

    if (_selected3DSR1Cam != L"") {
        std::vector<wxString> currentSelection;
        maya_execute(L"cmds.ls(selection=True)", currentSelection);

        if (currentSelection.size() >= 1) {
            //maya_execute(wxString::Format(L"cmds.select(%d)", currentSelection[0]).c_str());
            maya_execute(wxString::Format(L"cmds.select(\"%s\",  addFirst=True)", _selected3DSR1FOPLocator.c_str()).c_str());
            maya_execute(wxString::Format(L"cmds.align(x = 'mid', y = 'mid', z = 'mid', alignToLead = True)").c_str());
        }
    }
}

void stUiFrame::OnCenterFarClick(wxCommandEvent& event) {
    _selected3DSR1Cam = animList->GetStringSelection();

    if (_selected3DSR1Cam != L"") {
        /*locatorPos= cmds.getAttr(selectedLocator+".translate")[0] #tuple
        CamPos= cmds.getAttr(_selected3DSR1Cam+".translate")[0] #tuple
        CamRot= cmds.getAttr(_selected3DSR1Cam+".rotate")[0] #tuple
        CamVectX = rotation([0,0,-1],"X", CamRot[0])
        CamVectY = rotation(CamVectX,"Y", CamRot[1])
        CamVectZ = rotation(CamVectY,"Z", CamRot[2])
        CamVect = normerVecteur(CamVectZ)
        projectionLocator = dotProduct(CamVect , subVecteur(locatorPos , CamPos) )
        newLocatorPos = addVecteur(CamPos, multVecteur(CamVect, projectionLocator))
        cmds.setAttr (selectedLocator+".translate", newLocatorPos[0],newLocatorPos[1],newLocatorPos[2] )*/

        Vector3d locatorPos;
        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.translateX\")", _selected3DSR1FOPLocator.c_str()).c_str(), locatorPos.x());
        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.translateY\")", _selected3DSR1FOPLocator.c_str()).c_str(), locatorPos.y());
        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.translateZ\")", _selected3DSR1FOPLocator.c_str()).c_str(), locatorPos.z());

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

        Vector3d newLocatorPos = camPos + (camVect * projectionLocator);

        maya_execute(wxString::Format(L"cmds.setAttr(\"%s.translateX\", %f)", _selected3DSR1FOPLocator.c_str(), newLocatorPos.x()).c_str());
        maya_execute(wxString::Format(L"cmds.setAttr(\"%s.translateY\", %f)", _selected3DSR1FOPLocator.c_str(), newLocatorPos.y()).c_str());
        maya_execute(wxString::Format(L"cmds.setAttr(\"%s.translateZ\", %f)", _selected3DSR1FOPLocator.c_str(), newLocatorPos.z()).c_str());
    }
}

void stUiFrame::OnSelectNearClick(wxCommandEvent& event) {
    maya_execute(wxString::Format(L"cmds.select(\"%s\", replace=True)", _selected3DSR1NOPLocator.c_str()).c_str());
}

void stUiFrame::OnSnapNearClick(wxCommandEvent& event) {
    _selected3DSR1Cam = animList->GetStringSelection();

    if (_selected3DSR1Cam != L"") {
        std::vector<wxString> currentSelection;
        maya_execute(L"cmds.ls(selection=True)", currentSelection);

        if (currentSelection.size() >= 1) {
            //maya_execute(wxString::Format(L"cmds.select(%d)", currentSelection[0]).c_str());
            maya_execute(wxString::Format(L"cmds.select(\"%s\",  addFirst=True)", _selected3DSR1NOPLocator.c_str()).c_str());
            maya_execute(wxString::Format(L"cmds.align(x = 'mid', y = 'mid', z = 'mid', alignToLead = True)").c_str());
        }
    }
}

void stUiFrame::OnCenterNearClick(wxCommandEvent& event) {
    _selected3DSR1Cam = animList->GetStringSelection();

    if (_selected3DSR1Cam != L"") {
        /*locatorPos= cmds.getAttr(selectedLocator+".translate")[0] #tuple
        CamPos= cmds.getAttr(_selected3DSR1Cam+".translate")[0] #tuple
        CamRot= cmds.getAttr(_selected3DSR1Cam+".rotate")[0] #tuple
        CamVectX = rotation([0,0,-1],"X", CamRot[0])
        CamVectY = rotation(CamVectX,"Y", CamRot[1])
        CamVectZ = rotation(CamVectY,"Z", CamRot[2])
        CamVect = normerVecteur(CamVectZ)
        projectionLocator = dotProduct(CamVect , subVecteur(locatorPos , CamPos) )
        newLocatorPos = addVecteur(CamPos, multVecteur(CamVect, projectionLocator))
        cmds.setAttr (selectedLocator+".translate", newLocatorPos[0],newLocatorPos[1],newLocatorPos[2] )*/

        Vector3d locatorPos;
        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.translateX\")", _selected3DSR1NOPLocator.c_str()).c_str(), locatorPos.x());
        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.translateY\")", _selected3DSR1NOPLocator.c_str()).c_str(), locatorPos.y());
        maya_execute(wxString::Format(L"cmds.getAttr(\"%s.translateZ\")", _selected3DSR1NOPLocator.c_str()).c_str(), locatorPos.z());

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

        Vector3d newLocatorPos = camPos + (camVect * projectionLocator);

        maya_execute(wxString::Format(L"cmds.setAttr(\"%s.translateX\", %f)", _selected3DSR1NOPLocator.c_str(), newLocatorPos.x()).c_str());
        maya_execute(wxString::Format(L"cmds.setAttr(\"%s.translateY\", %f)", _selected3DSR1NOPLocator.c_str(), newLocatorPos.y()).c_str());
        maya_execute(wxString::Format(L"cmds.setAttr(\"%s.translateZ\", %f)", _selected3DSR1NOPLocator.c_str(), newLocatorPos.z()).c_str());
    }
}

void stUiFrame::OnLeftConvClick(wxCommandEvent& event) {
    transfert2Locator(L"ConvergencePlaneManualValue", _selected3DSR1ZPPLocator.c_str());
}

void stUiFrame::OnRightConvClick(wxCommandEvent& event) {
    transfert2Manual(L"ConvergencePlaneManualValue", _selected3DSR1ZPPLocator.c_str());
}

void stUiFrame::OnLeftFarClick(wxCommandEvent& event) {
    transfert2Locator(L"FarPlaneManualValue", _selected3DSR1FOPLocator.c_str());
}

void stUiFrame::OnRightFarClick(wxCommandEvent& event) {
    transfert2Manual(L"FarPlaneManualValue", _selected3DSR1FOPLocator.c_str());
}

void stUiFrame::OnLeftNearClick(wxCommandEvent& event) {
    transfert2Locator(L"NearPlaneManualValue", _selected3DSR1NOPLocator.c_str());
}

void stUiFrame::OnRightNearClick(wxCommandEvent& event) {
    transfert2Manual(L"NearPlaneManualValue", _selected3DSR1NOPLocator.c_str());
}
