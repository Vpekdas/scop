#pragma once

#include "Matrix4.hpp"
#include <cassert>
#include <stack>

class MatrixStack
{
public:
	explicit MatrixStack(const Matrix4& root)
	{
		_matrices.push(root);
	}

	void PushLocal(const Matrix4& local)
	{
		_matrices.push(local * Current());
	}

	void Pop()
	{
		assert(_matrices.size() > 1);
		_matrices.pop();
	}

	const Matrix4& Current() const
	{
		return _matrices.top();
	}

private:
	std::stack<Matrix4> _matrices;
};
