#include "stjobdispatchercmd.h"

std::map<wxString, boost::shared_ptr<stJobListener> > stJobDispatcherCmd::jobList;

void stJobDispatcherCmd::dispatch(wxString _cmds, float value)
{
    //Cherche l'entree dans la liste
    std::map<wxString, boost::shared_ptr<stJobListener> >::iterator it = jobList.find(_cmds);
    //Si le job listener a ete trouve on l'appel
    if (it != jobList.end()) {
        it->second->SendEvent(static_cast<float> (value));
    }
}

stJobDispatcherCmd::~stJobDispatcherCmd() {

}

void stJobDispatcherCmd::addJob(wxString attribute, boost::shared_ptr<stJobListener> job) {
    jobList[attribute] = job;
}

void stJobDispatcherCmd::removeJob(wxString attribute) {
    jobList.erase(attribute);
}

void stJobDispatcherCmd::clearJobs() {
    jobList.clear();
}
