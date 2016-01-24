#include "anode.h"

ANode::ANode()
{
}

ANode::~ANode()
{
}

void ANode::compute( const QMatrix4x4& parentMatrix )
{
	m_computedMatrix = parentMatrix * m_nodeMatrix;
}