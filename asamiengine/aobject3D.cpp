#include "aobject3D.h"

#include "aabstractlight.h"
#include "adirectionallight.h"

AObject3D::AObject3D()
	: AObject()
{
	setDrawable( true );
}

void AObject3D::initialize()
{
	initializeOpenGLFunctions();
	//prepareVAO();
}

void AObject3D::update( float time )
{
	float dt = time - currentTime();
	setTime( time );
}

void AObject3D::draw( QMatrix4x4 matrix, QMatrix4x4 worldMatrix, QList<AAbstractLight*> lights )
{	    
	//QOpenGLVertexArrayObject::Binder binder( &m_vao );	

	//QOpenGLShaderProgram* shader = m_material->shader();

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
	
	shader->setUniformValue( "matrix", matrix  );
	shader->setUniformValue( "worldMatrix", worldMatrix  );

	if ( isLightable() )
	{
		foreach ( const AAbstractLight* light, lights )
		{
			if ( light->type() == AAbstractLight::Directional )
			{
				ADirectionalLight* dLight = (ADirectionalLight*)( light );

				shader->setUniformValue( "dirLight.Color", dLight->color() );
				shader->setUniformValue( "dirLight.AmbientIntensity", dLight->ambientIntensity() );
				shader->setUniformValue( "dirLight.DiffuseIntensity", dLight->diffuseIntensity() );
				shader->setUniformValue( "dirLight.Direction", dLight->direction() );
			}
		}
	}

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

void AObject3D::prepareVAO()
{
	m_vao.create();
	{
		QOpenGLVertexArrayObject::Binder binder( &m_vao );

		// when vertex array state is binded to context
		// it remembers erevy association of attribute and binded buffer with current state
		m_material->bind();

		QOpenGLShaderProgram* shader = m_material->shader();
		shader->bind();

		// bind vertex buffer
		QOpenGLBuffer* vertexBuffer = m_geometry->vertexBuffer();
		vertexBuffer->bind();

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
	}
}