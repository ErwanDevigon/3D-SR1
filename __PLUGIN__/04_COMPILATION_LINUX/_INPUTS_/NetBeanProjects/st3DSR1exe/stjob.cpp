#include "stjob.h"

/*

def warn():
	print cmds.getAttr('stereoCamera.ConvergencePlaneManualValue')

a = cmds.scriptJob(attributeChange=['stereoCamera.ConvergencePlaneManualValue', warn])

cmds.scriptJob( kill=a, force=True)

*/

#include "stjobdispatchercmd.h"
#include "stmayaexecute.h"

wxString stJob::getAttr() const {
	return _attr;
}

wxString stJob::getCmds() const {
	return _cmds;
}

stJob::stJob(wxString attr, wxString cmds, boost::shared_ptr<stJobListener> listener) : _attr(attr), _cmds(cmds) {
	/*On on enleve le job si il y 'en a deja un d'associe*/
	stJobDispatcherCmd::removeJob(cmds);

	/*On s'ajoute a la table d'association*/
	stJobDispatcherCmd::addJob(cmds, listener);

        maya_async_execute(wxString::Format(L"st3DSR1JobDispatcherFactory.getJobDispatcher(\"%s\", \"%s\")", cmds.c_str(), attr.c_str()));

	/*
	Creer la callback qui sera appelee par la script job

	def stJobListener__cmds():
		cmds.stJobDispatcher(_cmds, cmds.getAttr(_attr))
	*/
	//maya_execute(wxString::Format(L"def stJobListener_%s():st3DSR1JobDispatcher(\"%s\", cmds.getAttr(\"%s\"))", cmds.c_str(), cmds.c_str(), attr.c_str()).wc_str());

	/*
	Creation du script job
	*/
	//maya_execute(wxString::Format(L"cmds.scriptJob(attributeChange=[\"%s\", stJobListener_%s])", attr.c_str(), cmds.c_str()).wc_str(), _id);
}

void stJob::kill() {
	/*
	Destruction du script job
	
	N'est pas appele par le destructeur car quand on ferme maya cela le fait planter
	*/
	//maya_execute(wxString::Format(L"cmds.scriptJob(kill=%d)", _id).wc_str());

        //maya_execute_nothread(wxString::Format(L"del stJobListener_%s", _cmds.c_str()).wc_str());
}

stJob::~stJob() {

}

/*
Liste des jobs cree
*/
std::list<boost::shared_ptr<stJob> > stJobFarm::_jobs;

void stJobFarm::addJob(wxString attr, wxString cmds, boost::shared_ptr<stJobListener> listener) {
	/*Creation du job et ajout de celui-ci dans la liste*/
	_jobs.push_back(boost::shared_ptr<stJob>(new stJob(attr, cmds, listener)));
	/*Ajout du l'entree du listener dans al table d'association*/
	stJobDispatcherCmd::addJob(cmds, listener);
}

void stJobFarm::clearJobs() {
        maya_async_execute(L"st3DSR1JobDispatcherFactory.clearJobs()");
	for (std::list<boost::shared_ptr<stJob> >::iterator i = _jobs.begin(); i != _jobs.end(); i++) {
		/*Suppression du scriptJob*/
		//(*i)->kill();
		/*Suppression de l'entree dans la table*/
		stJobDispatcherCmd::removeJob((*i)->getCmds());
	}

	/*Destruction des jobs*/
	_jobs.clear();
}
