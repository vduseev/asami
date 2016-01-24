#ifndef AMATERIAL_H
#define AMATERIAL_H

#include "atexture.h"
#include "asampler.h"
#include "atextureunit.h"
#include "ageometry.h"
#include "avertexattribute.h"

#include <QOpenGLFunctions_4_0_Core>
#include <QOpenGLShaderProgram>
#include <QList>

class AMaterial : protected QOpenGLFunctions_4_0_Core
{
public:
    AMaterial();
	~AMaterial();

    void bind();

    void setShaders( const QString& vertexShader,
                     const QString& fragmentShader );
    void setShaders( const QString& vertexShader,
                     const QString& geometryShader,
                     const QString& fragmentShader );
    void setShaders( const QString& vertexShader,
                     const QString& tessellationControlShader,
                     const QString& tessellationEvaluationShader,
                     const QString& geometryShader,
                     const QString& fragmentShader );

    void setShader( QOpenGLShaderProgram* shader );
	void setColor( QVector4D color );
	void setColor( float r, float g, float b, float a );

    QOpenGLShaderProgram* shader() { return m_shader; }

    void setTextureUnit( GLuint unit, ATexture* texture, ASampler* sampler );
    void setTextureUnit( GLuint unit, ATexture* texture, ASampler* sampler, const QByteArray& uniformName );
    ATextureUnit textureUnit( GLuint unit ) const;

private:
    QOpenGLShaderProgram* m_shader;

    QMap<GLuint, ATextureUnit> m_units;
    QMap<GLuint, QByteArray> m_uniformNames;

	QVector4D m_color;
};

#endif
