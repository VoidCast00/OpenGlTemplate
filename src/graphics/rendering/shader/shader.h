#ifndef OPENGLTEMPLATE_SHADER_H
#define OPENGLTEMPLATE_SHADER_H

#include <string>
#include <glad/glad.h>
#include "util/non_copyable.h"


class Shader : non_copyable{
public:
    GLuint ID{};
    Shader(const char* vertexSource, const char* fragmentSource);
    ~Shader();

    void use() const;

    template<typename  T>
    void setData(const std::string& varName, const T& data)const;



private:

    const char* m_vertexSource;
    const char* m_fragmentSource;
    
    static unsigned int CompileShader(unsigned int type, const char* source);
    static unsigned int CreateProgram(const char* vertexSource, const char* fragmentSource);
    static void CheckCompileErrors(unsigned int shader, const std::string& type);
};

template<typename  T>
void Shader::setData(const std::string &varName,const T &data)const
{
    if constexpr (std::is_same_v<T , bool>) {
        glUniform1i(glGetUniformLocation(ID, varName.c_str()), static_cast<int>(data));
    }
    else if constexpr (std::is_same_v<T, float>) {
        glUniform1f(glGetUniformLocation(ID, varName.c_str()), data);
    }
    else if constexpr (std::is_same_v<T, int>) {
        glUniform1i(glGetUniformLocation(ID, varName.c_str()), data);
    }
    else if constexpr (std::is_same_v<T ,  double>) {
        glUniform1d(glGetUniformLocation(ID, varName.c_str()), data);
    }
    else {
        static_assert(sizeof(T) == 0, "Unsupported type");
    }
}



#endif //OPENGLTEMPLATE_SHADER_H
