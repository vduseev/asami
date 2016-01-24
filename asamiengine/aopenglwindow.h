#ifndef AOPENGLWINDOW_H
#define AOPENGLWINDOW_H


#include <QWindow>
#include <QOpenGLFunctions_4_0_Core>
#include <QList>
#include <QTime>

class QPainter;
class QOpenGLContext;
class QOpenGLPaintDevice;

class AAbstractScene;

class AOpenGLWindow : public QWindow, protected QOpenGLFunctions_4_0_Core
{
    Q_OBJECT

public:
	// learn: the explicit keyword forbids implicit conversions
	// http://stackoverflow.com/questions/121162/what-does-the-explicit-keyword-in-c-mean
	// ***-***-***-***
    explicit AOpenGLWindow(QWindow *parent = 0);
    ~AOpenGLWindow();
	
public slots:
    void render();
	
    void initializeOpenGLContext();
	void resizeOpenGL();
	void updateOpenGL();

protected:	
    void keyPressEvent( QKeyEvent* e );
    void keyReleaseEvent( QKeyEvent* e );
    void mousePressEvent( QMouseEvent* e );
    void mouseReleaseEvent( QMouseEvent* e );
    void mouseMoveEvent( QMouseEvent* e );
	
private:
	void initialize();

    QOpenGLContext *m_context;
    QOpenGLPaintDevice *m_device;
	bool m_isEngineInitialized;
	bool m_isSceneInitialized;

	bool m_leftButtonPressed;
	bool m_isFullscreen;
    QPoint m_prevPos;
    QPoint m_pos;
	QTime m_time;	
    int m_frame;

	QList<AAbstractScene*>* m_scenes;
	AAbstractScene* m_currentScene;
};

#endif