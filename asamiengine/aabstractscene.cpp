#include "aabstractscene.h"

#include "anode.h"
#include "aobject3D.h"
#include "aabstractlight.h"

AAbstractScene::AAbstractScene(void)
{
}

AAbstractScene::~AAbstractScene(void)
{
}

void AAbstractScene::initialize()
{
	// initialize object tree
	m_objectTree = new ANode();
	m_objectTree->initialize();
}

void AAbstractScene::update( float time )
{
	m_objectTree->update( time );
}

void AAbstractScene::render()
{
}

void AAbstractScene::resize( int width, int height )
{
}

void AAbstractScene::addObject3D( AObject3D* object )
{
	m_objects.append( object );
}

void AAbstractScene::addLight3D( AAbstractLight* object )
{
	m_lights.append( object );
}

void AAbstractScene::setCentralNode( ANode* node )
{
	node->setParent( m_objectTree );
	m_objectTree->addLeaf( node );
}

void AAbstractScene::renderObjects3D( QMatrix4x4 cameraViewMatrix, QMatrix4x4 cameraProjMatrix, QList<AAbstractLight*> lights )
{
	m_objectTree->render( cameraViewMatrix, cameraProjMatrix, lights );
}

void AAbstractScene::renderObjects3D( QMatrix4x4 perspectiveProjection, QList<AAbstractLight*> lights )
{
	m_objectTree->render( perspectiveProjection, lights );
}

void AAbstractScene::renderObjects3D()
{
	m_objectTree->render();
}

void AAbstractScene::keyPressEvent( Qt::Key key )
{
}

void AAbstractScene::keyReleaseEvent( Qt::Key key )
{
}

void AAbstractScene::mousePressEvent( QMouseEvent* e )
{
}

void AAbstractScene::mouseReleaseEvent( QMouseEvent* e )
{
}

void AAbstractScene::mouseMoveEvent( QMouseEvent* e )
{
}