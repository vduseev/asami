#include "aloadingscreen.h"

#include "abillboard.h"
#include "anode.h"
#include "aabstractlight.h"

#include <QList>

ALoadingScreen::ALoadingScreen(void)
	: m_aspect( 0 )
{
}

ALoadingScreen::~ALoadingScreen(void)
{
}

void ALoadingScreen::initialize()
{
	AAbstractScene::initialize();
		
	ABillboard* billboard = new ABillboard();
	billboard->initialize( "textures/loading/asami_electro.png" );
	AAbstractScene::addObject3D( billboard );

	ANode* plane = new ANode();
	plane->initialize();
	plane->setObject( billboard );
	plane->scaleObject( 0.5f );
	plane->translate( 0, 0, -3.0f );
	AAbstractScene::setCentralNode( plane );

	m_billboard = plane;
}

void ALoadingScreen::update( float time )
{
	AAbstractScene::update( time );
}

void ALoadingScreen::render()
{
	QMatrix4x4 persProj;
	persProj.perspective( 45.0f, m_aspect, 0.1f, 10.0f );

	QList<AAbstractLight*> lights;

	AAbstractScene::renderObjects3D( persProj, lights );
}

void ALoadingScreen::resize( int width, int height )
{
	m_aspect = (float)width / height;

	AAbstractScene::resize( width, height );
}
