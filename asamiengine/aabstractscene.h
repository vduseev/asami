#ifndef AABSTRACTSCENE_H
#define AABSTRACTSCENE_H

#include <QObject>
#include <QKeyEvent>
#include <QMouseEvent>

class ANode;
class AObject3D;
class AAbstractLight;

class AAbstractScene : public QObject
{
	Q_OBJECT

public:
	AAbstractScene(void);
	~AAbstractScene(void);

	virtual void initialize();
	virtual void update( float time );
	virtual void render();
	virtual void resize( int width, int height );

	void addObject3D( AObject3D* object );
	void addLight3D( AAbstractLight* light );
	
	void setCentralNode( ANode* node );

	void renderObjects3D( QMatrix4x4 cameraViewMatrix, QMatrix4x4 cameraProjMatrix, QList<AAbstractLight*> lights );
	void renderObjects3D( QMatrix4x4 projection, QList<AAbstractLight*> lights );
	void renderObjects3D();	

	virtual void keyPressEvent( Qt::Key key );
    virtual void keyReleaseEvent( Qt::Key key );
    virtual void mousePressEvent( QMouseEvent* e );
    virtual void mouseReleaseEvent( QMouseEvent* e );
    virtual void mouseMoveEvent( QMouseEvent* e );

protected:
	QList<AObject3D*> m_objects;
	QList<AAbstractLight*> m_lights;

	bool m_leftButtonPressed;
    QPoint m_prevPos;
    QPoint m_pos;

private:
	ANode* m_objectTree;
};

#endif