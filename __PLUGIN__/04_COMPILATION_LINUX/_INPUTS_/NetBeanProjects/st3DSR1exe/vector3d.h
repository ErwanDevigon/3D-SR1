#ifndef VECTOR3D_H
#define VECTOR3D_H

#include <boost/shared_ptr.hpp>

#define PI (3.141592653589793f)
#define RADIANS(x) ((x*PI)/(180.f))
#define DEGREES(x) ((x*180.f)/(PI))

#include "referential.h"

/*
Classe utilisee pour faire des calculs sur des vecteurs
*/
class Vector3d
{
public:
    Vector3d();
    Vector3d(float x, float y, float z);
	Vector3d(boost::shared_ptr<Referential> ref, float x, float y, float z);
    Vector3d(const Vector3d& other);
    Vector3d& operator=(const Vector3d& other);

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

	boost::shared_ptr<Referential> getRef() const;

    Vector3d rotateX(float angle) const;
    Vector3d rotateY(float angle) const;
    Vector3d rotateZ(float angle) const;

	/*Fonctions qui devrait servir lors de l'utilisation d'un referentiel*/
	float angleX() const;
	float angleY() const;
	float angleZ() const;

	float norm() const;
	Vector3d normalize() const;

	/*Exprime ce vecteur dans le referentiel ref*/
	Vector3d toRef(boost::shared_ptr<Referential> ref) const;
protected:
private:
    float _x;
    float _y;
    float _z;

	boost::shared_ptr<Referential> _ref;
	std::list<boost::shared_ptr<Referential> > browseTree(boost::shared_ptr<Referential> root, boost::shared_ptr<Referential> target) const;
};

/*Surchage de l'operateur * pour faire un operateur de produit scalaire*/
float operator*(const Vector3d &v1, const Vector3d &v2);

Vector3d operator*(const Vector3d &v1, float v);

Vector3d operator+(const Vector3d &v1, const Vector3d &v2);
Vector3d operator-(const Vector3d &v1, const Vector3d &v2);

#endif // VECTOR3D_H
