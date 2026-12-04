#include "Vector3d.h"
#include <math.h>

#include <list>
#include <map>

Vector3d::Vector3d()
{

}

Vector3d::Vector3d(float x, float y, float z) : _x(x), _y(y), _z(z) {

};

Vector3d::Vector3d(boost::shared_ptr<Referential> ref, float x, float y, float z) : _ref(ref), _x(x), _y(y), _z(z) {

};

Vector3d::Vector3d(const Vector3d& other) : _ref(other._ref), _x(other._x), _y(other._y), _z(other._z)
{
    //copy ctor
}

Vector3d Vector3d::rotateX(float angle) const
{
    Vector3d result;

    float rad = RADIANS(angle);

    result._x = _x;
    result._y = ::cos(rad) * _y - ::sin(rad) * _z;
    result._z = ::sin(rad) * _y + ::cos(rad) * _z;

    return result;
}

Vector3d Vector3d::rotateY(float angle) const
{
    Vector3d result;

    float rad = RADIANS(angle);

    result._x = ::cos(rad) * _x + ::sin(rad) * _z;
    result._y = _y;
    result._z = -::sin(rad) * _x + ::cos(rad) * _z;

    return result;
}

Vector3d Vector3d::rotateZ(float angle) const
{
    Vector3d result;

    float rad = RADIANS(angle);

    result._x = ::cos(rad) * _x - ::sin(rad) * _y;
    result._y = ::sin(rad) * _x + ::cos(rad) * _y;
    result._z = _z;

    return result;
}

float Vector3d::angleX() const {
	Vector3d tmp_vec(_ref, 0.f, 0.f, 1.f);

	if (_y >=0.)
		return -DEGREES(::acos((*this * tmp_vec) /  (norm() * tmp_vec.norm())));
	else
		return DEGREES(::acos((*this * tmp_vec) /  (norm() * tmp_vec.norm())));
}

float Vector3d::angleY() const {
	Vector3d tmp_vec(_ref, 0.f, 0.f, 1.f);

	if (_y >=0.)
		return DEGREES(::acos((*this * tmp_vec) /  (norm() * tmp_vec.norm())));
	else
		return -DEGREES(::acos((*this * tmp_vec) /  (norm() * tmp_vec.norm())));
}

float Vector3d::angleZ() const {
	Vector3d tmp_vec(_ref, 1.f, 0.f, 0.f);

	if (_y >=0.)
		return DEGREES(::acos((*this * tmp_vec) /  (norm() * tmp_vec.norm())));
	else
		return -DEGREES(::acos((*this * tmp_vec) /  (norm() * tmp_vec.norm())));
}

float Vector3d::norm() const {
	return ::sqrt(_x * _x + _y * _y + _z * _z);
}


Vector3d Vector3d::normalize() const
{
	float norm = this->norm();

	return Vector3d(_x / norm, _y / norm, _z / norm);
}

Vector3d Vector3d::toRef(boost::shared_ptr<Referential> ref) const {
	if (ref == _ref)
		return Vector3d(*this);

	/*Liste des ref en remontant*/
	std::list<boost::shared_ptr<Referential> > up_stack;

	up_stack.push_front(_ref);
	while ((*up_stack.begin())->getParent() != NULL) {
		up_stack.push_front((*up_stack.begin())->getParent());
	}

	/*Liste des ref en descendant*/
	std::list<boost::shared_ptr<Referential> > down_stack;
	if (*up_stack.begin() == ref)
		down_stack.push_back(*up_stack.begin());
	else
		down_stack = browseTree(*up_stack.begin(), ref);

	/*Elimine les doublons*/
	while (*up_stack.begin() == *down_stack.begin())
	{
		up_stack.erase(up_stack.begin());
		down_stack.erase(down_stack.begin());

		if (up_stack.size() == 0 || down_stack.size() == 0)
			break;
	}

	Vector3d current_vect(*this);
	/*Fait la conversion vers le haut*/
	for (std::list<boost::shared_ptr<Referential> >::reverse_iterator i_ref = up_stack.rbegin();
		i_ref != up_stack.rend(); ++i_ref)
	{
		current_vect = current_vect.rotateZ(-(*i_ref)->cz()).rotateY(-(*i_ref)->cy()).rotateX(-(*i_ref)->cx());
	}

	/*Fait la conversion vers le bas*/
	for (std::list<boost::shared_ptr<Referential> >::iterator i_ref = down_stack.begin();
		i_ref != down_stack.end(); ++i_ref)
	{
		current_vect = current_vect.rotateX((*i_ref)->cx()).rotateY((*i_ref)->cy()).rotateZ((*i_ref)->cz());
	}

	current_vect._ref = ref;

	return current_vect;
}

float operator*(const Vector3d &v1, const Vector3d &v2)
{
	if (v1.getRef() == v2.getRef())
		return v1.cx() * v2.cx() + v1.cy() * v2.cy() + v1.cz() * v2.cz();
	else
		return v1 * v2.toRef(v1.getRef());
}

Vector3d operator*(const Vector3d &v1, float v)
{
    return Vector3d(v1.cx() * v, v1.cy() * v, v1.cz() * v);
}

Vector3d operator+(const Vector3d &v1, const Vector3d &v2)
{
    if (v1.getRef() == v2.getRef())
		return Vector3d(v1.cx() + v2.cx(), v1.cy() + v2.cy(), v1.cz() + v2.cz());
	else
		return v1 + v2.toRef(v1.getRef());
}

Vector3d operator-(const Vector3d &v1, const Vector3d &v2)
{
    if (v1.getRef() == v2.getRef())
		return Vector3d(v1.cx() - v2.cx(), v1.cy() - v2.cy(), v1.cz() - v2.cz());
	else
		return v1 - v2.toRef(v1.getRef());
}

Vector3d& Vector3d::operator=(const Vector3d& other)
{
    if (this == &other) return *this; // handle self assignment

    _x = other._x;
    _y = other._y;
    _z = other._z;
	_ref = other._ref;

    return *this;
}

std::list<boost::shared_ptr<Referential> > Vector3d::browseTree(boost::shared_ptr<Referential> root, boost::shared_ptr<Referential> target) const
{
	std::list<boost::shared_ptr<Referential> > result;
	
	/*On ajoute ce noeud sur le chemin*/
	result.push_back(root);

	for (std::list<boost::shared_ptr<Referential> >::iterator i_ref = root->getChildren().begin();
		i_ref != root->getChildren().end(); ++i_ref) {
			if (*i_ref == target) {
				/*Si la cible a ete trouvee on l'ajoute sur le chemin*/
				result.push_back(*i_ref);
				return result;
			} else {
				/*Ajoute le chemin des sous branches*/
				std::list<boost::shared_ptr<Referential> > browse_result = browseTree(*i_ref, target);
				result.insert(result.end(), browse_result.begin(), browse_result.end());
			}
	}

	/*Si la cible na pas ete trouvee sur cette branche on ne retourne rien*/
	if (result.size() == 1)
		result.clear();
	return result;
}

boost::shared_ptr<Referential> Vector3d::getRef() const {
	return _ref;
}
