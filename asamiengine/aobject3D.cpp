#include "aobject3D.h"

#include "amaterial.h"
#include "ageometry.h"
#include "aabstractlight.h"
#include "adirectionallight.h"
#include "alight3Dset.h"
#include "anode.h"

#include <qdebug.h>

AObject3D::AObject3D()
	: m_initCounter( 0 )
	, m_isAssociated( false )
	, m_isVisible( true )
{
	initializeOpenGLFunctions();
}

AObject3D::AObject3D( 
	bool light,
	bool physics )
	: m_initCounter( 2 )
	, m_allowLight( light )
	, m_allowPhysics( physics )
	, m_isAssociated( false )
	, m_isVisible( true )
{
	initializeOpenGLFunctions();
}

AObject3D::~AObject3D() {}

void AObject3D::update( float time ) {}

void AObject3D::draw( 
	const QMatrix4x4& projectionMatrix, 
	const QMatrix4x4& viewMatrix, 
	ALight3DSet* lights )
{	    
	//if ( !m_isVisible )
	//	return;

	//if ( m_initCounter < 2 )	{ m_allowLight = true; m_allowPhysics = false; }

	// bind material (shader, texture units)
	m_material->bind();
	
	// bind vertex buffer
	QOpenGLBuffer* vertexBuffer = m_geometry->vertexBuffer();
	vertexBuffer->bind();
	
	QOpenGLShaderProgram* shader = m_material->shader();
	// associate vertex attributes defined in geometry with shader
	foreach ( AVertexAttribute* attribute, m_geometry->vertexAttributes() )
	{
		shader->setAttributeBuffer( 
			attribute->name(),
			attribute->type(),
			attribute->offset(),
			attribute->tupleSize(),
			attribute->stride() );
		shader->enableAttributeArray( attribute->name() );
	}

	// bind index attribute
	QOpenGLBuffer* indexBuffer = m_geometry->indexBuffer();
	indexBuffer->bind();
	
	// If object is associated with node it gets node`s conversion matrix. Else it gets identity matrix.
	//QMatrix4x4 nodeMatrix	= ( m_isAssociated ) ? m_associatedNode->computedMatrix() : QMatrix4x4();
	//QMatrix4x4 worldMatrix	= nodeMatrix * m_localMatrix;
	QMatrix4x4 worldMatrix;
	//QMatrix4x4 finalMatrix	= projectionMatrix * viewMatrix * worldMatrix;
	QMatrix4x4 finalMatrix = viewMatrix * m_localMatrix;
	shader->setUniformValue( "finalMatrix", finalMatrix  );
	//shader->setUniformValue( "worldMatrix", worldMatrix  );

	//if ( m_allowLight )
	//{
	//	for (int i = 0; i < lights->count(); i++ )
	//	{
	//		const AAbstractLight* light = lights->at( i );
	//	
	//		if ( light->type() == AAbstractLight::Directional )
	//		{
	//			ADirectionalLight* dLight = (ADirectionalLight*)( light );

	//			shader->setUniformValue( "dirLight.Color", dLight->color() );
	//			shader->setUniformValue( "dirLight.AmbientIntensity", dLight->ambientIntensity() );
	//			shader->setUniformValue( "dirLight.DiffuseIntensity", dLight->diffuseIntensity() );
	//			shader->setUniformValue( "dirLight.Direction", dLight->direction() );
	//		}
	//	}
	//}

	int indexCount = m_geometry->indexCount();
	glDrawElements( GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, 0 );
}

void AObject3D::setMaterial( AMaterial* material )
{
	m_material = material;
}

void AObject3D::setGeometry( AGeometry* geometry )
{
	m_geometry = geometry;
}