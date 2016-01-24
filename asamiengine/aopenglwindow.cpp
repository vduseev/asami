#include "aopenglwindow.h"

#include "aabstractscene.h"
#include "aloadingscreen.h"
#include "ascene.h"

#include <QCoreApplication>
#include <QKeyEvent>
#include <QOpenGLShaderProgram>
#include <QOpenGLFunctions_4_0_Core>
#include <QOpenGLContext>
#include <QOpenGLPaintDevice>
#include <QDebug>
#include <QScreen>
#include <QTimer>
#include <QPainter>

AOpenGLWindow::AOpenGLWindow(QWindow *parent)
    : QWindow(parent)
	, m_isFullscreen( false )
    , m_frame(0)
    , m_context(0)
    , m_device(0)
	, m_leftButtonPressed( false )
	, m_isEngineInitialized( false )
	, m_isSceneInitialized( false )
{
    setSurfaceType(QWindow::OpenGLSurface);

	// Make sure we tell OpenGL about new OpenGLWindow sizes
    connect( this, SIGNAL( widthChanged( int ) ), this, SLOT( resizeOpenGL() ) );
    connect( this, SIGNAL( heightChanged( int ) ), this, SLOT( resizeOpenGL() ) );

	// This timer drives the scene updates
    QTimer* timer = new QTimer( this );
    connect( timer, SIGNAL( timeout() ), this, SLOT( updateOpenGL() ) );
    timer->start( 16 );

	QSurfaceFormat format;
	format.setSamples( 4 );
	setFormat( format );
	resize( 1000, 750 );
	setTitle( "ASAMI render engine" );

	m_scenes = new QList<AAbstractScene*>();

	initializeOpenGLContext();
}

AOpenGLWindow::~AOpenGLWindow()
{
    delete m_device;
}

void AOpenGLWindow::initializeOpenGLContext()
{	
    if (!m_context) {
        m_context = new QOpenGLContext( this );
        m_context->setFormat( requestedFormat() );
        m_context->create();
    }

    m_context->makeCurrent( this );
}

void AOpenGLWindow::render()
{
    //if (!isExposed())
    //    return;
	glClear( GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );
    m_context->makeCurrent(this);
	
	m_currentScene->render();
    m_context->swapBuffers(this);

	++m_frame;
}

void AOpenGLWindow::resizeOpenGL()
{
	if ( m_isEngineInitialized )
	{
		glViewport( 0, 0, width(), height() );
		m_currentScene->resize( width(), height() );
	}
}

void AOpenGLWindow::updateOpenGL()
{
	if ( !m_isEngineInitialized )
	{
		initialize();
	}
	else if (!m_isSceneInitialized )
	{
		AScene* scene = new AScene();
		scene->initialize();

		//m_scenes->append( scene );
		m_currentScene = scene;
		
		resizeOpenGL();
		m_isSceneInitialized = true;
	}

	float time = m_time.elapsed() / 1000.0f;
	m_currentScene->update( time );

	render();
}

void AOpenGLWindow::initialize()
{
	m_context->makeCurrent( this );
	initializeOpenGLFunctions();

	glEnable( GL_DEPTH_TEST );
	glEnable( GL_CULL_FACE );
	glEnable( GL_BLEND );
	glBlendFunc( GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA );
	glClearColor( 0.0f, 0.0f, 0.0f, 1.0f );
	
	ALoadingScreen* loadingScreen = new ALoadingScreen();
	loadingScreen->initialize();

	m_scenes->append( loadingScreen );
	m_currentScene = loadingScreen;

	m_time.start();
	m_isEngineInitialized = true;

	// update viewport and scene aspect ratio
	resizeOpenGL();
}

void AOpenGLWindow::keyPressEvent( QKeyEvent* e )
{
    switch ( e->key() )
    {
        case Qt::Key_Escape:
            QCoreApplication::instance()->quit();
            break;

        default:
            QWindow::keyPressEvent( e );
    }

	m_currentScene->keyPressEvent( (Qt::Key)e->key() );
}

void AOpenGLWindow::keyReleaseEvent( QKeyEvent* e )
{
    switch ( e->key() )
    {
		case Qt::Key_Return:
			if ( !m_isFullscreen )
			{
				QWindow::showFullScreen();
				m_isFullscreen = true;
			}
			else
			{
				QWindow::showNormal();
				m_isFullscreen = false;
			}
			break;

        default:
            QWindow::keyReleaseEvent( e );
    }

	m_currentScene->keyReleaseEvent( (Qt::Key)e->key() );
}

void AOpenGLWindow::mousePressEvent( QMouseEvent* e )
{
    if ( e->button() == Qt::LeftButton )
    {
        m_leftButtonPressed = true;
        m_pos = m_prevPos = e->pos();
    }
    QWindow::mousePressEvent( e );

	if ( m_isSceneInitialized )
		m_currentScene->mousePressEvent( e );
}

void AOpenGLWindow::mouseReleaseEvent( QMouseEvent* e )
{
    if ( e->button() == Qt::LeftButton )
        m_leftButtonPressed = false;
    QWindow::mouseReleaseEvent( e );

	if ( m_isSceneInitialized )
		m_currentScene->mouseReleaseEvent( e );
}

void AOpenGLWindow::mouseMoveEvent( QMouseEvent* e )
{
    if ( m_leftButtonPressed )
    {
        m_pos = e->pos();
        m_prevPos = m_pos;
    }
    QWindow::mouseMoveEvent( e );

	if ( m_isSceneInitialized )
		m_currentScene->mouseMoveEvent( e );
}
