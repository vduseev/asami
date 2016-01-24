#ifndef ANODE_H
#define ANODE_H

#include <QMatrix4x4>
#include <QQuaternion>

// TODO: change parameter isChanged when matrix is changed

class ANode
{
public:
	ANode();
	~ANode();

	QMatrix4x4& computedMatrix()	{ return m_computedMatrix; }
	QMatrix4x4& matrix()			{ return m_nodeMatrix; }

	void compute( const QMatrix4x4& parentMatrix );

	void scale( float x, float y, float z )	{ m_nodeMatrix.scale( x, y, z ); }
	void scale( const QVector3D& vector )	{ m_nodeMatrix.scale( vector ); }
	void scale( float factor )				{ m_nodeMatrix.scale( factor ); }

	void rotate( float angle, float x, float y, float z )	{ m_nodeMatrix.rotate( angle, x, y, z ); }
	void rotate( float angle, const QVector3D& vector )		{ m_nodeMatrix.rotate( angle, vector ); }
	void rotate( const QQuaternion& quaternion )			{ m_nodeMatrix.rotate( quaternion ); }

	void translate( float x, float y, float z )	{ m_nodeMatrix.translate( x, y, z ); }
	void translate( const QVector3D& vector )	{ m_nodeMatrix.translate( vector ); }

private:
	QMatrix4x4 m_nodeMatrix;
	QMatrix4x4 m_computedMatrix;
};

#endif