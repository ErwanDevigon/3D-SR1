/* 
 * File:   stMayaCom.cpp
 * Author: u
 * 
 * Created on October 14, 2010, 4:33 PM
 */

#include "stMayaCom.h"
#include "stjobdispatchercmd.h"
#include "stapp.h"
#include "stwndid.h"
#include "guidGen.h"

#include <wx/tokenzr.h>

BEGIN_EVENT_TABLE(stMayaCom, wxEvtHandler)
EVT_SOCKET(ID_SocketCom, stMayaCom::socketHandler)
END_EVENT_TABLE()

stMayaCom *stMayaCom::instance = NULL;
wxString stMayaCom::_port;

stMayaCom::stMayaCom() {
    _socket.SetEventHandler(*this, ID_SocketCom);
    _socket.SetNotify(wxSOCKET_INPUT_FLAG | wxSOCKET_LOST_FLAG);
    _socket.Notify(true);

    _addr.Hostname(L"localhost");
    _addr.Service(_port);

    /*Connexion*/
    _socket.Connect(_addr, false);

    if (!_socket.WaitOnConnect(3)) {
        /*error handling*/
    }

    _socketinput = new wxSocketInputStream(_socket);
    _input = new wxTextInputStream(*_socketinput);

    _socketoutput = new wxSocketOutputStream(_socket);
    _output = new wxTextOutputStream(*_socketoutput);
}

stMayaCom::~stMayaCom() {
    delete _socketinput;
    delete _socketoutput;

    delete _input;
    delete _output;

    _socket.Close();
}

stMayaCom *stMayaCom::getInstance() {
    if (instance == NULL)
        instance = new stMayaCom();

    return instance;
}

wxString stMayaCom::getPort() {
    return _port;
}

void stMayaCom::setPort(wxString port) {
    _port = port;
}

void stMayaCom::dispatchMessage(wxString data) {
    wxString code = data.BeforeFirst(L' ');

    if (code == L"1") {
             stMayaCom::getInstance()->append_response(data.Mid(2));
    } else {
        if (code == L"2") {
            wxString _cmds = data.AfterFirst(L' ').BeforeLast(L' ');
            wxString value = data.AfterLast(L' ');

            double valuef;
            if (value.ToDouble(&valuef))
                stMayaCom::getInstance()->process_job(_cmds, static_cast<float> (valuef));
        } else {
            if (code == L"3") {
                runUi();
            }
        }
    }
}

void stMayaCom::execute(wxString command) {
    write_request(wxString::Format(L"2 %s\n", command.c_str()));
}

void stMayaCom::execute_async(wxString command) {

    write_request(wxString::Format(L"3 %s\n", command.c_str()));
}

void stMayaCom::execute_main_thread(wxString command) {
    write_request(wxString::Format(L"6 %s\n", command.c_str()));
}

void stMayaCom::execute_main_thread(wxString command, wxString &result) {
    unsigned long long guid = guidGen::getInstance()->nextGuid();
    write_request(wxString::Format(L"4 %llu %s\n", guid, command.c_str()));

    result = wait_for_response(guid);
}

void stMayaCom::execute_main_thread(wxString command, float &result) {
    unsigned long long guid = guidGen::getInstance()->nextGuid();
    write_request(wxString::Format(L"4 %llu %s\n", guid, command.c_str()));

    wxString value = wait_for_response(guid);
    double valuef;
    if (value.ToDouble(&valuef)) {
        result = static_cast<float> (valuef);
    } else result = 0.f;
}

void stMayaCom::execute_main_thread(wxString command, int &result) {
    unsigned long long guid = guidGen::getInstance()->nextGuid();
    write_request(wxString::Format(L"4 %llu %s\n", guid, command.c_str()));

    wxString value = wait_for_response(guid);

    long valuel;
    if (value.ToLong(&valuel))
        result = valuel;
    else
        result = -1;
}

void stMayaCom::execute_main_thread(wxString command, std::vector<wxString> &result) {
    unsigned long long guid = guidGen::getInstance()->nextGuid();
    write_request(wxString::Format(L"5 %llu %s\n", guid, command.c_str()));

    wxString value = wait_for_response(guid);
    wxStringTokenizer tokenizer(value, L"#!#");
    while (tokenizer.HasMoreTokens()) {
        wxString token = tokenizer.GetNextToken();
        if (token.Length() > 0)
            result.push_back(token);
    }
}

void stMayaCom::execute_main_thread(wxString command, std::vector<int> &result) {
    unsigned long long guid = guidGen::getInstance()->nextGuid();
    write_request(wxString::Format(L"5 %llu %s\n", guid, command.c_str()));

    wxString value = wait_for_response(guid);
    wxStringTokenizer tokenizer(value, L"#!#");
    while (tokenizer.HasMoreTokens()) {
        long valuel;
        if (tokenizer.GetNextToken().ToLong(&valuel))
            result.push_back(valuel);
    }
}

void stMayaCom::write_request(wxString request) {
    _output->WriteString(request);
}

bool stMayaCom::isConnected() {
    return _socket.IsConnected();
}

wxString stMayaCom::read_line() {
    return _input->ReadLine();
}

void stMayaCom::append_response(wxString response) {
    unsigned long long guid;
    
    response.BeforeFirst(L' ').ToULongLong(&guid);


    _responsequeue[guid] = response.AfterFirst(L' ');
}

void stMayaCom::process_job(wxString _cmds, float value) {
    stJobDispatcherCmd::dispatch(_cmds, value);
}

wxString stMayaCom::wait_for_response(unsigned long long guid) {
    wxString result = L"";

    std::map<unsigned long long, wxString>::iterator it;
    while (true) {
        it = _responsequeue.find(guid);
        
        if (it != _responsequeue.end())
            break;

        wxString data = _input->ReadLine();
        dispatchMessage(data);
    }

    result = _responsequeue[guid];
    _responsequeue.erase(it);

    return result;
}

void stMayaCom::socketHandler(wxSocketEvent& event) {
    if (event.GetSocketEvent() == wxSOCKET_INPUT) {
        wxString data = _input->ReadLine();
        dispatchMessage(data);
    } else {
        if (event.GetSocketEvent() == wxSOCKET_LOST) {
            cleanupUi();
        }
    }
}

void stMayaCom::send_license_status(bool license_status) {
    if (license_status)
        write_request(L"1\n");
    else
        write_request(L"0\n");
}


