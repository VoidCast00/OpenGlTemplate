#ifndef VAO_CLASS_H
#define VAO_CLASS_H

#include<glad/glad.h>
#include "graphics/objects/GLObject.h"

//Vertex Array Object ===============================



class VAO : GLObject
{
private:
	GLuint ID{};
public:
	VAO();
	~VAO();
	void init();
	[[nodiscard]] GLuint getID() const;
	void attachVertexBuffer(GLuint slot, const GLuint& vbo, GLsizei stride) const;
	void attachElementBuffer(const GLuint& eboID) const;
	void addAttrib(GLuint location, GLuint slot, GLint count, GLenum type, GLuint offset) const;
	void Bind() const;
	void Unbind() const;
};

#endif