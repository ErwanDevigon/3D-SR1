#ifndef STJOBDISPATCHERCMD_H
#define STJOBDISPATCHERCMD_H

#include <maya/MPxCommand.h>
#include <map>
#include <boost/shared_ptr.hpp>
#include <wx/wx.h>

#include "stjob.h"
#include "stjoblistener.h"

/*Cette commande est appele par les scriptjob et est charge d'orienter l'appel vers le bon listener*/

/*Elle fait la correspondance grace au tableau jobList*/

class stJobDispatcherCmd : public MPxCommand
{
	/*Liste des jobs par attribut et listener associe*/
	static std::map<wxString, boost::shared_ptr<stJobListener> > jobList;
public:
    static void *creator();

    MStatus doIt(const MArgList& args);

	/*Ajoute une nouvelle correspondance a la table*/
	static void addJob(wxString attribute, boost::shared_ptr<stJobListener> job);
	/*Enleve une correspondance*/
	static void removeJob(wxString attribute);
	/*Supprime toutes les correspondances*/
	static void clearJobs();

	virtual ~stJobDispatcherCmd();
};

#endif
