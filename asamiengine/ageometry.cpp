#include "ageometry.h"

#include "asimpletexturevertex.h"

AGeometry::AGeometry()
{
	m_vertexBufferAllocatedCount = 0;
	m_indexBufferAllocatedCount = 0;
		
	m_vertexBuffer = new QOpenGLBuffer( QOpenGLBuffer::VertexBuffer );
	m_vertexBuffer->create();

	m_indexBuffer = new QOpenGLBuffer( QOpenGLBuffer::IndexBuffer );
	m_indexBuffer->create();
}

AGeometry::~AGeometry() {}

void AGeometry::setUsagePattern( QOpenGLBuffer::UsagePattern pattern, QOpenGLBuffer::Type type )
{
	if ( type == QOpenGLBuffer::VertexBuffer )
		m_vertexBuffer->setUsagePattern( pattern );
	else if (type == QOpenGLBuffer::IndexBuffer )
		m_indexBuffer->setUsagePattern( pattern );
}

void AGeometry::setVertices( QVector3D* vertices, int vertexCount, int offsetElements )
{
	m_vertexBuffer->bind();

	int size = sizeof( QVector3D );
	int bytesCount = vertexCount * size;
	int offset = offsetElements * size;

	if ( m_vertexBufferAllocatedCount < offset + bytesCount )
	{
		m_vertexBuffer->allocate( offset + bytesCount + size );
		m_vertexBuffer->write( offset, vertices, bytesCount );
		m_vertexBufferAllocatedCount = offset + bytesCount;
	}
	else
	{
		m_vertexBuffer->write( offset, vertices, bytesCount );
	}

	m_vertexBuffer->release();

	m_vertexCount = vertexCount;
}

void AGeometry::setVertices( AAbstractVertex* vertices, int vertexCount, int offsetElements )
{
	m_vertexBuffer->bind();

	int size = vertices->size();
	int bytesCount = vertexCount * size;
	int offset = offsetElements * size;

	if ( m_vertexBufferAllocatedCount < offset + bytesCount )
	{
		m_vertexBuffer->allocate( offset + bytesCount + size );
		m_vertexBuffer->write( offset, vertices, bytesCount );
		m_vertexBufferAllocatedCount = offset + bytesCount;
	}
	else
	{
		m_vertexBuffer->write( offset, vertices, bytesCount );
	}

	m_vertexBuffer->release();

	m_vertexCount = vertexCount;
}

void AGeometry::setIndices( GLuint* indices, int indexCount, int offsetElements )
{
	m_indexBuffer->bind();

	int bytesCount = indexCount * sizeof( GLuint );
	int offset = offsetElements * sizeof( GLuint );

	if ( m_indexBufferAllocatedCount < bytesCount ||
		 m_indexBufferAllocatedCount == 0 )
	{
		m_indexBuffer->allocate( indices, offset + bytesCount );
		m_indexBufferAllocatedCount = offset + bytesCount;
	}
	else
	{
		m_indexBuffer->write( offset, indices, bytesCount );
	}

	m_indexBuffer->release();

	m_indexCount = indexCount;
}

void AGeometry::setVertexAttribute( AVertexAttribute* vertexAttribute )
{
	m_vertexAttributes.append( vertexAttribute );
}

void AGeometry::calculateNormals(
	ASimpleTextureVertex* vertices, int vertCount, 
	GLuint* indices, int indCount )
{
	for ( int i = 0; i < indCount; i += 3 )
	{
		int index0 = indices[ i ],
			index1 = indices[ i + 1 ],
			index2 = indices[ i + 2 ];

		QVector3D v1 = vertices[ index1 ].position - vertices[ index0 ].position;
		QVector3D v2 = vertices[ index2 ].position - vertices[ index0 ].position;

		QVector3D normal = QVector3D::normal( v2, v1 );

		vertices[ index0 ].normal += normal;
		vertices[ index1 ].normal += normal;
		vertices[ index2 ].normal += normal;
	}

	for ( int i = 0; i < vertCount; i++ )
	{
		vertices[ i ].normal.normalize();
	}
}