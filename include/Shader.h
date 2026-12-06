/* prevent header being included more than once */
#pragma once

#include <string>
#include <glad/gl.h>
#include <glm/glm.hpp>

class Shader {
    public: 
        Shader(const std::string& vertexPath, const std::string& fragmentPath);
        /* destructor */
        ~Shader();

        Shader(const Shader&) = delete;
        Shader& operator=(const Shader&) = delete;

        void use() const;
        GLuint id() const { return m_id; }

        void setInt(const std::string& name, int value) const;
        void setFloat(const std::string& name, float value) const;
        void setVec2(const std::string& name, const glm::vec2& value) const;
        void setVec3(const std::string& name, const glm::vec3& value) const;
        void setMat4(const std::string& name, const glm::mat4& value) const;

    private: 
        GLuint m_id = 0;
};
