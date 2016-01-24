#include "aloadingscreen.h"

#include "abillboard.h"
#include "anode.h"
#include "aabstractlight.h"
#include "atesttriangle.h"

#include <QList>

ALoadingScreen::ALoadingScreen()
	: m_aspect( 0 )
{
}

ALoadingScreen::~ALoadingScreen(void)
{
}

void ALoadingScreen::initialize()
{		
	//ABillboard* billboard = new ABillboard( "textures/loading/asami_electro.png" );
	//billboard->scale( 0.2f );
	//billboard->translate( 0, 0, -3 );
	//AAbstractScene::addObject3D( billboard );	

	ATestTriangle* triangle = new ATestTriangle();
	triangle->scale( 0.5f );
	AAbstractScene::addObject3D( triangle );
}

void ALoadingScreen::update( float time )
{
	QMatrix4x4 projection, identity;
	//projection.perspective( 45.0f, m_aspect, 0.1f, 10.0f );
	identity.rotate( 50 * time, 0, 1, 0 );

	AAbstractScene::setCameraViewMatrix( identity );
	AAbstractScene::setCameraProjectionMatrix( projection );


	AAbstractScene::update( time );
}

void ALoadingScreen::render()
{
	AAbstractScene::render();
}

void ALoadingScreen::resize( int width, int height )
{
	m_aspect = (float)width / height;
}
