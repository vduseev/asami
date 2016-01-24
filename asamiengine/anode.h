#ifndef ANODE_H
#define ANODE_H

#include "aabstractlight.h"

#include <QOpenGLFunctions_4_0_Core>
#include <QOpenGLContext>
#include <QOpenGLShaderProgram>
#include <QMatrix4x4>
#include <QDebug>
#include <QList>

class AObject;

class ANode
{
public:
	ANode( bool isParent = false );
	ANode( ANode* parent );

	void initialize();
	void update( float time );
	void render( QMatrix4x4 cameraViewMatrix, QMatrix4x4 cameraProjMatrix, QList<AAbstractLight*> lights );
	void render( QMatrix4x4 perspectiveProjection, QList<AAbstractLight*> lights );
	void render();

	void translate( float x, float y, float z );
	void rotate( float angle, float x, float y, float z );
	void scale( float x, float y, float z );
	void scale( float factor );

	void scaleObject( float x, float y, float z );
	void scaleObject( float factor );

	void setObject( AObject* object ) { m_object = object; m_hasObject = true; }
	void setParent( ANode* parent ) { m_parent = parent; }
	void addLeaf( ANode* leaf );

private:
	bool			m_isParent;
	bool			m_hasObject;

	QList<ANode*>	m_leafs;
	ANode*			m_parent;

	AObject*		m_object;
	QMatrix4x4		m_nodeMatrix;
	QMatrix4x4		m_objectMatrix;

	float m_time;

	void updateObject( float time );
	void renderObject( QMatrix4x4 cameraViewMatrix, QMatrix4x4 cameraProjMatrix, QList<AAbstractLight*> lights );
	void renderObject( QMatrix4x4 perspectiveProjection, QList<AAbstractLight*> lights );
	void renderObject();
};

#endif