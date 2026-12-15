#pragma once

#include "math/Matrix4.hpp"
#include <cstdint>
#include <string>
#include <unordered_map>

class ShaderOpenGL
{
public:
	ShaderOpenGL(const std::string& vertexPath, const std::string& fragmentPath);
	~ShaderOpenGL();

	void Bind() const;
	void Unbind() const;

	void SetUniform1i(const std::string& name, float value);
	void SetUniform1f(const std::string& name, float value);
	void SetUniform3f(const std::string& name, const Vector3& value);
	void SetUniformMat4f(const std::string& name, const Matrix4& matrix);

private:
	uint32_t CompileShader(unsigned int type, const std::string& source);
	uint32_t CreateShader(const std::string& vertexShader, const std::string& fragmentShader);

	int GetUniformLocation(const std::string& name);

	uint32_t _rendererId;
	std::unordered_map<std::string, int> _uniformCache;
};
