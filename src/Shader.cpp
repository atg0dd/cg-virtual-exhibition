#include "Shader.h"
#include <fstream>
#include <sstream>
#include <cstdio>
#include <glm/gtc/type_ptr.hpp>

static std::string readFile(const std::string& path)
{
    std::ifstream file(path);
    if (!file)
    {
        std::fprintf(stderr, "Failed to open a file: %s\n", path.c_str());
        return "";
    }

    std::stringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

/*
 * GLSL is just a text. 
 * The GPU can't run a text. So it has to be translated into 
 * machine code for the specific GPU.
 * This translation is "compiling a shader"
 *
 * type -- GL_VERTEX_SHADER | GL_FRAGMENT_SHADER
 */
static GLuint compileShader(GLenum type, const std::string& source, const std::string& path)
{
    GLuint s = glCreateShader(type);
    const char* src = source.c_str();
    glShaderSource(s, 1, &src, nullptr);
    glCompileShader(s);

    GLint ok = 0;
    glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok)
    {
        char log[1024];
        glGetShaderInfoLog(s, sizeof(log), nullptr, log);
        std::fprintf(stderr, "Shader compile error in %s:\n%s\n", path.c_str(), log);
    }

    return s;
}

Shader::Shader(const std::string& vertexPath, const std::string& fragmentPath)
{
    std::string vertSrc = readFile(vertexPath);
    std::string fragSrc = readFile(fragmentPath);

    GLuint vs = compileShader(GL_VERTEX_SHADER, vertSrc, vertexPath);
    GLuint fs = compileShader(GL_FRAGMENT_SHADER, fragSrc, fragmentPath);

    m_id = glCreateProgram();
    glAttachShader(m_id, vs);
    glAttachShader(m_id, fs);
    glLinkProgram(m_id);

    GLint ok = 0;
    glGetProgramiv(m_id, GL_LINK_STATUS, &ok);
    if (!ok)
    {
        char log[1024];
        glGetProgramInfoLog(m_id, sizeof(log), nullptr, log);
        std::fprintf(stderr, "Shader link error(%s + %s):\n%s\n", vertexPath.c_str(), fragmentPath.c_str(), log);
    }
    
    glDeleteShader(vs);
    glDeleteShader(fs);
}

Shader::~Shader()
{
    glDeleteProgram(m_id);
}

void Shader::use() const
{
    glUseProgram(m_id);
}

void Shader::setInt(const std::string& name, int value) const
{
    glUniform1i(glGetUniformLocation(m_id, name.c_str()), value);
}

void Shader::setFloat(const std::string& name, float value) const
{
    glUniform1f(glGetUniformLocation(m_id, name.c_str()), value);
}

void Shader::setVec2(const std::string& name, const glm::vec2& value) const
{
    glUniform2fv(glGetUniformLocation(m_id, name.c_str()), 1, glm::value_ptr(value));
}

void Shader::setVec3(const std::string& name, const glm::vec3& value) const
{
    glUniform3fv(glGetUniformLocation(m_id, name.c_str()), 1, glm::value_ptr(value));
}

void Shader::setMat4(const std::string& name, const glm::mat4& value) const
{
    glUniformMatrix4fv(glGetUniformLocation(m_id, name.c_str()), 1, GL_FALSE, glm::value_ptr(value));
}


