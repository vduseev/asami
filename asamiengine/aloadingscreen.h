#ifndef ALOADINGSCREEN_H
#define ALOADINGSCREEN_H

#include "aabstractscene.h"

class ANode;

class ALoadingScreen : public AAbstractScene
{
public:
	ALoadingScreen(void);
	~ALoadingScreen(void);

	void initialize();
	void render();
	void update( float time );
	void resize( int width, int height );

private:

	ANode* m_billboard;
	float m_aspect;
};

#endif

