#include "anode.h"

#include "aobject.h"
#include "aobject3D.h"

ANode::ANode( bool isParent )
	: m_object( 0 )
	, m_parent( 0 )
	, m_isParent( isParent )
	, m_hasObject( false )
{
}

ANode::ANode( ANode* parent )
	: m_object( 0 )
	, m_parent( parent )
	, m_isParent( false )
	, m_hasObject( false )
{
}

void ANode::initialize()
{
	m_nodeMatrix.setToIdentity();
	m_objectMatrix.setToIdentity();
}

void ANode::addLeaf( ANode* leaf )
{
	m_leafs.append( leaf );
}

void ANode::update( float time )
{
	m_time = time;

	if ( m_hasObject )
	{
		updateObject( time );
	}

	foreach (ANode* leaf, m_leafs)
	{
		leaf->update( time );
	}
}

void ANode::render( QMatrix4x4 cameraViewMatrix, QMatrix4x4 cameraProjMatrix, QList<AAbstractLight*> lights )
{
	if ( m_hasObject && m_object->isDrawable() )
	{
		renderObject( cameraViewMatrix, cameraProjMatrix, lights );
	}

	foreach (ANode* leaf, m_leafs)
	{
		leaf->render( cameraViewMatrix, cameraProjMatrix, lights );
	}
}

void ANode::render( QMatrix4x4 perspectiveProjection, QList<AAbstractLight*> lights )
{
	if ( m_hasObject && m_object->isDrawable() )
	{
		renderObject( perspectiveProjection, lights );
	}

	foreach (ANode* leaf, m_leafs)
	{
		leaf->render( perspectiveProjection, lights );
	}
}

void ANode::render()
{
	if ( m_hasObject && m_object->isDrawable() )
	{
		renderObject();
	}

	foreach (ANode* leaf, m_leafs)
	{
		leaf->render();
	}
}

void ANode::translate( float x, float y, float z )
{
	m_nodeMatrix.translate( x, y, z );
}

void ANode::rotate( float angle, float x, float y, float z )
{
	m_nodeMatrix.rotate( angle, x, y, z );
}

void ANode::scale( float x, float y, float z )
{
	m_nodeMatrix.scale( x, y, z );
}

void ANode::scale( float factor )
{
	m_nodeMatrix.scale( factor );
}

void ANode::scaleObject( float x, float y, float z )
{
	m_objectMatrix.scale( x, y, z );
}

void ANode::scaleObject( float factor )
{
	m_objectMatrix.scale( factor );
}

void ANode::updateObject( float time )
{
	m_object->update( time );
}

void ANode::renderObject( QMatrix4x4 cameraViewMatrix, QMatrix4x4 cameraProjMatrix, QList<AAbstractLight*> lights )
{
	QMatrix4x4 parent = ( m_isParent ) ? QMatrix4x4() : m_parent->m_nodeMatrix;

	QMatrix4x4 worldMatrix =
		parent * 
		m_nodeMatrix * 
		m_objectMatrix;

	QMatrix4x4 matrix = 
		cameraProjMatrix *
		cameraViewMatrix * 
		worldMatrix;

	m_object->draw( matrix, worldMatrix, lights );
}

void ANode::renderObject( QMatrix4x4 perspectiveProjection, QList<AAbstractLight*> lights )
{
	QMatrix4x4 parent = ( m_isParent ) ? QMatrix4x4() : m_parent->m_nodeMatrix;

	QMatrix4x4 worldMatrix =
		parent * 
		m_nodeMatrix * 
		m_objectMatrix;

	QMatrix4x4 matrix = 
		perspectiveProjection * 
		worldMatrix;

	m_object->draw( matrix, worldMatrix, lights );
}

void ANode::renderObject()
{
	QMatrix4x4 parent = ( m_isParent ) ? QMatrix4x4() : m_parent->m_nodeMatrix;

	QMatrix4x4 worldMatrix =
		parent * 
		m_nodeMatrix * 
		m_objectMatrix;

	QMatrix4x4 matrix = worldMatrix;

	QList<AAbstractLight*> lights;

	m_object->draw( matrix, worldMatrix, lights );
}