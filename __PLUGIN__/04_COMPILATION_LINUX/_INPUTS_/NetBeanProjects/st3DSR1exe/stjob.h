#ifndef STJOB_H
#define STJOB_H

#include "wx/wx.h"
#include <boost/shared_ptr.hpp>
#include "stjoblistener.h"
#include <list>

/* Cette permet de creer un script job sur un attribut */
class stJob {
	wxString _attr, _cmds;
	int _id;
public:
	/*Retourne le nom de l'attribut qui va etre surveille*/
	wxString getAttr() const;
	/*Retourne le nom de la commande qu iva etre appellee quand l'attribut va changer*/
	wxString getCmds() const;

	/*Supprime le job et la callback python, n'est pas mis dans le destructeur car maya s'arrete ou que l'on decharge le plug-in ca bug*/
	void kill();

	stJob(wxString attr, wxString cmds, boost::shared_ptr<stJobListener> listener);
	virtual ~stJob();
};

/*Cette classe permet de gerer la liste des jobs*/
class stJobFarm {
	/*Liste des jobs actuellement crees*/
	static std::list<boost::shared_ptr<stJob> > _jobs;
public:
	/*Fonction a utiliser pour creer un job*/
	static void addJob(wxString attr, wxString cmds, boost::shared_ptr<stJobListener> listener);
	/*Fonction qui detruit tous les jobs*/
	static void clearJobs();
};

#endif
