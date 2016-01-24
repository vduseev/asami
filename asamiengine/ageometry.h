#ifndef AGEOMETRY_H
#define AGEOMETRY_H

#include "aabstractvertex.h"

#include <QOpenGLBuffer>
#include <QList>

class ASimpleTextureVertex;

class AGeometry
{
public:
	AGeometry();
	~AGeometry();

	class VertexData
	{
	public:
		VertexData(void);
		VertexData( const QByteArray& name, GLenum type, int offset, int tupleSize, int stride = 0 );
		~VertexData(void);

		void setName( const QByteArray& name ) { m_name = name; }
		const char* name() { return m_name.data(); }

		void setType( GLenum type ) { m_type = type; }
		GLenum type() const { return m_type; }

		void setOffset( int offset ) { m_offset = offset; }
		int offset() const { return m_offset; }

		void setTupleSize( int tupleSize ) { m_tupleSize = tupleSize; }
		int tupleSize() const { return m_tupleSize; }

		void setStride( int stride ) { m_stride = stride; }
		int stride() const { return m_stride; }

	private:
		const void* m_data;
		QByteArray	m_name;
		GLenum		m_type;
		int m_offset;
		int m_tupleSize;
		int m_stride;
	};

	void setUsagePattern( QOpenGLBuffer::UsagePattern pattern, QOpenGLBuffer::Type bufferType );

	void setVertexData( const void* data, 

	void setVertices( QVector3D* vertices, int vertexCount, int offsetElements = 0 );
	void setVertices( AAbstractVertex* vertices, int vertexCount, int offsetElements = 0 );
	void setIndices( GLuint* indices, int indexCount, int offsetElements = 0 );
	void setVertexAttribute( const QByteArray& name, int offset, int tupleSize, int stride = 0 );

	void setVetexBuffer( QOpenGLBuffer* vertexBuffer ) { m_vertexBuffer = vertexBuffer; }
	QOpenGLBuffer* vertexBuffer() { return m_vertexBuffer; }

	void setIndexBuffer( QOpenGLBuffer* indexBuffer ) { m_indexBuffer = indexBuffer; }
	QOpenGLBuffer* indexBuffer() { return m_indexBuffer; }

	void setVertexAttribute( AVertexAttribute* vertexAttribute );
	QList<AVertexAttribute*> vertexAttributes() { return m_vertexAttributes; }

	int vertexCount() const { return m_vertexCount; }
	int indexCount() const { return m_indexCount; }

	static void calculateNormals( 
		ASimpleTextureVertex* vertices, int vertexCount, 
		GLuint* indices, int indexCount );

private:
	QOpenGLBuffer* m_vertexBuffer;
	QOpenGLBuffer* m_indexBuffer;

	QList<AVertexAttribute*> m_vertexAttributes;

	int m_vertexBufferAllocatedCount;
	int m_indexBufferAllocatedCount;
	
	int m_vertexCount;
	int m_indexCount;
};

#endif

