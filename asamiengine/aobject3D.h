#ifndef ASOME_H
#define ASOME_H

#include "aobject.h"
#include "amaterial.h"
#include "ageometry.h"
#include "avertexattribute.h"

#include <QOpenGLVertexArrayObject>
#include <QOpenGLShaderProgram>

class AObject3D : public AObject
{
public:
	AObject3D();
	
	// explaining of virtual methods
	// http://stackoverflow.com/questions/2391679/can-someone-explain-c-virtual-methods
	//
	virtual void initialize();
	virtual void update( float time );
	virtual void draw( QMatrix4x4 matrix, QMatrix4x4 worldMatrix, QList<AAbstractLight*> lights );

	bool isLightable() const { return m_isLightable; }

	void setMaterial( AMaterial* material );
	void setGeometry( AGeometry* geometry );

protected:
	bool m_isLightable;

private:
	void prepareVAO();

	QOpenGLVertexArrayObject m_vao;
    
	AMaterial* m_material;
	AGeometry* m_geometry;
};

#endif