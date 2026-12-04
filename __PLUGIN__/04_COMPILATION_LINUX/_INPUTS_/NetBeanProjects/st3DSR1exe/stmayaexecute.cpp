#include "stmayaexecute.h"

#include "stMayaCom.h"

void maya_execute_nothread(wxString cmd) {
    stMayaCom::getInstance()->execute(cmd);
}

void maya_execute(wxString cmd) {
    stMayaCom::getInstance()->execute_main_thread(cmd);
}

void maya_async_execute(wxString cmd) {
    stMayaCom::getInstance()->execute_async(cmd);
}

void maya_execute(wxString cmd, wxString &result) {
    stMayaCom::getInstance()->execute_main_thread(cmd, result);
}

void maya_execute(wxString cmd, float &result) {
    stMayaCom::getInstance()->execute_main_thread(cmd, result);
}

void maya_execute(wxString cmd, int &result) {
    stMayaCom::getInstance()->execute_main_thread(cmd, result);
}

void maya_execute(wxString cmd, std::vector<wxString> &result) {
    stMayaCom::getInstance()->execute_main_thread(cmd, result);
}

void maya_execute(wxString cmd, std::vector<int> &result) {
    stMayaCom::getInstance()->execute_main_thread(cmd, result);
}