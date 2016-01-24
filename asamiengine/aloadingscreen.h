#ifndef ALOADINGSCREEN_H
#define ALOADINGSCREEN_H

#include "aabstractscene.h"

class ALoadingScreen : public AAbstractScene
{
public:
	ALoadingScreen();
	~ALoadingScreen();

	void initialize();
	void update( float time );
	void render();
	void resize( int width, int height );

private:
	float m_aspect;
};

#endif

