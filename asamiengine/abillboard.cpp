#include "abillboard.h"

#include "amaterial.h"
#include "ageometry.h"
#include "avertexattribute.h"
#include "asimpletexturevertex.h"

ABillboard::ABillboard(void)
{
	m_isLightable = false;
}

ABillboard::~ABillboard(void)
{
}

void ABillboard::initialize( const QString& textureFile)
{
	AObject3D::initialize();

	prepareGeometry();
	prepareMaterial( textureFile );
}

void ABillboard::prepareMaterial( const QString& textureFile )
{
	AMaterial* material = new AMaterial();
	material->setShaders( "shaders/billboard.vert", "shaders/billboard.frag" );

	ASampler* sampler = new ASampler();
    sampler->create();
    sampler->setMinificationFilter( GL_LINEAR_MIPMAP_LINEAR );
    sampler->setSamplerParameterF( GL_TEXTURE_MAX_ANISOTROPY_EXT, 16.0f );
    sampler->setMagnificationFilter( GL_LINEAR );
	sampler->setWrapMode( ASampler::DirectionS, GL_CLAMP_TO_EDGE );
    sampler->setWrapMode( ASampler::DirectionT, GL_CLAMP_TO_EDGE );

	QImage image( textureFile );
    ATexture* texture = new ATexture();
    texture->create();
    texture->bind();
    texture->setImage( image );
    texture->generateMipMaps();
    material->setTextureUnit( 1, texture, sampler, QByteArrayLiteral( "billboardTexture" ) );

	setMaterial( material );
}

void ABillboard::prepareGeometry()
{
	AGeometry* billboard = new AGeometry();

	billboard->initialize();

	billboard->setUsagePattern( QOpenGLBuffer::StaticDraw, QOpenGLBuffer::VertexBuffer );
	billboard->setUsagePattern( QOpenGLBuffer::StaticDraw, QOpenGLBuffer::IndexBuffer );
	
	ASimpleTextureVertex vertices[ 4 ];
	vertices[ 0 ].coordinate = QVector3D( -1.0f, 1.0f, 0.0f );
	vertices[ 1 ].coordinate = QVector3D( 1.0f, 1.0f, 0.0f );
	vertices[ 2 ].coordinate = QVector3D( 1.0f, -1.0f, 0.0f );
	vertices[ 3 ].coordinate = QVector3D( -1.0f, -1.0f, 0.0f );
	vertices[ 0 ].texCoords = QVector2D( 0.0f, 1.0f );
	vertices[ 1 ].texCoords = QVector2D( 1.0f, 1.0f );
	vertices[ 2 ].texCoords = QVector2D( 1.0f, 0.0f );
	vertices[ 3 ].texCoords = QVector2D( 0.0f, 0.0f );
	
	GLuint indices[ 12 ];
	indices[ 0 ]	= 0;
	indices[ 1 ]	= 2;
	indices[ 2 ]	= 1;
	indices[ 3 ]	= 0;
	indices[ 4 ]	= 3;
	indices[ 5 ]	= 2;

	indices[ 6 ]	= 0;
	indices[ 7 ]	= 1;
	indices[ 8 ]	= 2;
	indices[ 9 ]	= 0;
	indices[ 10 ]	= 2;
	indices[ 11 ]	= 3;

	billboard->setVertices( vertices, sizeof( QVector3D ) + sizeof( QVector2D ), 4 );
	billboard->setIndices( indices,	12 );

	AVertexAttribute* positionAttribute = new AVertexAttribute(
		QByteArrayLiteral( "posAttr" ), GL_FLOAT, 
		0, 3, sizeof( QVector3D ) + sizeof( QVector2D ) );
	AVertexAttribute* textureCoordAttribute = new AVertexAttribute(
		QByteArrayLiteral( "texCoordAttr" ), GL_FLOAT, 
		sizeof( QVector3D ), 3, sizeof( QVector3D ) + sizeof( QVector2D ) );

	billboard->setVertexAttribute( positionAttribute );
	billboard->setVertexAttribute( textureCoordAttribute );

	setGeometry( billboard );
}
