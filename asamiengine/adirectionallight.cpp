#include "adirectionallight.h"

ADirectionalLight::ADirectionalLight(void)
{
	setLight( true );
	setDrawable( false );

	m_type = Directional;
}

ADirectionalLight::~ADirectionalLight(void)
{
}

void ADirectionalLight::setDirection( QVector3D direction )
{
	m_direction = direction.normalized();
}
