#include "stjobdispatchercmd.h"

#include <maya/MArgList.h>

std::map<wxString, boost::shared_ptr<stJobListener> > stJobDispatcherCmd::jobList;

MStatus stJobDispatcherCmd::doIt(const MArgList& args)
{	
	if (args.length() == 2) {
		/*Recupere le nom de l'entree dans la table d'association*/
		MString attr;
		args.get(0, attr);
		/*Recupere la valeur de l'attribut*/
		double new_value;
		args.get(1, new_value);

		/*Cherche l'entree dans la liste*/
		std::map<wxString, boost::shared_ptr<stJobListener> >::iterator it = jobList.find(attr.asWChar());
		/*Si le job listener a ete trouve on l'appel*/
		if (it != jobList.end()) {
			it->second->SendEvent(static_cast<float>(new_value));
		}
	}
	
	return MS::kSuccess;
}

stJobDispatcherCmd::~stJobDispatcherCmd () {

}

void *stJobDispatcherCmd::creator()
{
    return new stJobDispatcherCmd ();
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
