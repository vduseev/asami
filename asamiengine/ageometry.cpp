#include "ageometry.h"

AGeometry::AGeometry()
{
	m_vertexBufferAllocatedCount = 0;
	m_indexBufferAllocatedCount = 0;
}

void AGeometry::initialize()
{
	m_vertexBuffer = new QOpenGLBuffer( QOpenGLBuffer::VertexBuffer );
	m_vertexBuffer->create();

	m_indexBuffer = new QOpenGLBuffer( QOpenGLBuffer::IndexBuffer );
	m_indexBuffer->create();
}

void AGeometry::setUsagePattern( QOpenGLBuffer::UsagePattern pattern, QOpenGLBuffer::Type type )
{
	if ( type == QOpenGLBuffer::VertexBuffer )
		m_vertexBuffer->setUsagePattern( pattern );
	else if (type == QOpenGLBuffer::IndexBuffer )
		m_indexBuffer->setUsagePattern( pattern );
}

void AGeometry::setVertices( AAbstractVertex* vertices, int vertexSize, int vertexCount, int offsetElements )
{
	m_vertexBuffer->bind();

	int size = vertexSize;
	int bytesCount = vertexCount * size;
	int offset = offsetElements * size;

	if ( m_vertexBufferAllocatedCount < offset + bytesCount )
	{
		m_vertexBuffer->allocate( vertices, offset + bytesCount + size );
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
