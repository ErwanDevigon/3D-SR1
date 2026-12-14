#include "referential.h"

Referential::Referential(float x, float y, float z) : _x(x), _y(y), _z(z) {

}

void Referential::setParent(boost::shared_ptr<Referential> parent)
{
	/*Si on a deja un parent on s'enleve de sa liste des fils*/
	if (_parent != NULL) {
		_parent->getChildren().remove(shared_from_this());
	}

	/*On s'ajoute dans la liste des fils du parent*/
	_parent = parent;
	_parent->getChildren().push_back(shared_from_this());
}

Referential::Referential(const Referential& other) : _x(other._x), _y(other._y), _z(other._z),
_parent(other._parent),
_children(other._children)
{

}