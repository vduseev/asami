#ifndef ABILLBOARD_H
#define ABILLBOARD_H

#include "aobject3D.h"

#include <QString>

class ABillboard : public AObject3D
{
public:
	ABillboard(void);
	~ABillboard(void);

	void initialize( const QString& textureFile );

private:
	void prepareGeometry();
	void prepareMaterial( const QString& textureFile );
};

#endif

