/* 
 * File:   stMayaCom.h
 * Author: u
 *
 * Created on October 14, 2010, 4:33 PM
 */

#ifndef _STMAYACOM_H
#define	_STMAYACOM_H

#include <wx/socket.h>
#include <wx/txtstrm.h>
#include <wx/sckstrm.h>

#include <vector>
#include <map>

/*
 * Cette classe permet de communiquer avec linux_com.py qu iest dans la partie lib du plugin
 *
 */

class stMayaCom : public wxEvtHandler {
public:
    stMayaCom();
    virtual ~stMayaCom();

    static wxString getPort();
    static void setPort(wxString port);
    static stMayaCom *getInstance();

    void execute(wxString command);
    void execute_async(wxString command);
    void execute_main_thread(wxString command);

    void execute_main_thread(wxString command, wxString &result);
    void execute_main_thread(wxString command, float &result);
    void execute_main_thread(wxString command, int &result);

    void execute_main_thread(wxString command, std::vector<wxString> &result);
    void execute_main_thread(wxString command, std::vector<int> &result);

    bool isConnected();


    wxString wait_for_response(unsigned long long guid);

    void send_license_status(bool license_status);
protected:
    DECLARE_EVENT_TABLE()
private:
    void socketHandler(wxSocketEvent& event);
    void dispatchMessage(wxString data);
    wxIPV4address _addr;
    wxSocketClient _socket;

    wxSocketInputStream *_socketinput;
    wxSocketOutputStream *_socketoutput;

    wxTextInputStream *_input;
    wxTextOutputStream *_output;

    static stMayaCom *instance;
    static wxString _port;

    wxCondition *_readercondition;
    wxMutex *_readermutex;

    wxMutex _writemutex, _responsemutex, _requestmutex;

    std::map<unsigned long long, wxString> _responsequeue;

    void write_request(wxString request);

    wxString read_line();

    void append_response(wxString response);

    void process_job(wxString _cmds, float value);
};

#endif	/* _STMAYACOM_H */

