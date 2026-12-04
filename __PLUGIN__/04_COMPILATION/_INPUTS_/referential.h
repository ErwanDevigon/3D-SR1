#ifndef REFERENTIAL_H
#define REFERENTIAL_H

#include <boost/shared_ptr.hpp>
#include <list>

#include <boost/enable_shared_from_this.hpp> 

/*
Cette classe est censee facilter les calculs des rotation avec vector3d, en creant un arbre de referentiels
et effectuant automatiquement les transformations trigo

Elle a ete créée pour le portage sous 3DSMAX

Mais ce n'est pas tres bien conçu et ne fonctionne pas
*/
class Referential : public boost::enable_shared_from_this<Referential> {
public:
	Referential(float x, float y, float z);

	Referential(const Referential& other);

	float &x()
    {
        return _x;
    }
    float &y()
    {
        return _y;
    }
    float &z()
    {
        return _z;
    }
    float cx() const
    {
        return _x;
    }
    float cy() const
    {
        return _y;
    }
    float cz() const
    {
        return _z;
    }

	/*Retourne la liste des refs fils*/
	std::list<boost::shared_ptr<Referential> > &getChildren()
	{
		return _children;
	}

	boost::shared_ptr<Referential> getParent()
	{
		return _parent;
	}

	void setParent(boost::shared_ptr<Referential> parent);
private:
	float _x, _y, _z;

	/*ref parent*/
	boost::shared_ptr<Referential> _parent;
	/*liste des refs fils*/
	std::list<boost::shared_ptr<Referential> > _children;
};


#endif
