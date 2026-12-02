#pragma once
#include "Instanced.h"

template <typename T>
dodo::instanced::instanced_array<T>::instanced_array(size_t size) : instance_array_(size)
{
}

template <typename T>
dodo::instanced::instanced_array<T>::instanced_array(const instanced_array<T> &other)
{
	instance_array_ = other.instance_array_;
}
template <typename T>
dodo::instanced::instanced_array<T>::instanced_array(instanced_array<T> &&other) noexcept
{
	instance_vbo_handle_ = other.instance_vbo_handle_;
	instance_array_ = std::move(other.instance_array_);
	other.instance_vbo_handle_ = 0;
}
template <typename T>
dodo::instanced::instanced_array<T> &dodo::instanced::instanced_array<T>::operator=(const instanced_array<T> &other)
{
	instance_array_ = other.instance_array_;
	return *this;
}
template <typename T>
dodo::instanced::instanced_array<T> &dodo::instanced::instanced_array<T>::operator=(instanced_array<T> &&other) noexcept
{
	instance_vbo_handle_ = other.instance_vbo_handle_;
	instance_array_ = std::move(other.instance_array_);
	other.instance_vbo_handle_ = 0;
	return *this;
}
template <typename T>
dodo::instanced::instanced_array<T>::~instanced_array()
{
	if (instance_vbo_handle_ != 0)
	{
		glDeleteBuffers(1, &instance_vbo_handle_);
	}
}

template <typename T>
void dodo::instanced::instanced_array<T>::bind(mesh_base *mesh)
{
	if (instance_vbo_handle_ != 0)
	{
		return;
	}
	glGenBuffers(1, &instance_vbo_handle_);
	glBindVertexArray(mesh->vao_handle());
	glBindBuffer(GL_ARRAY_BUFFER, instance_vbo_handle_);
	T::bind(mesh->get_free_input_location());
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
}

template <typename T>
uint dodo::instanced::instanced_array<T>::array_size() const
{
	return instance_array_.size();
}

template <typename T>
void dodo::instanced::instanced_array<T>::set_array_size(uint elements)
{
	instance_array_.resize(elements);
}

template <typename T>
void dodo::instanced::instanced_array<T>::update_instance_buffer()
{
	glBindBuffer(GL_ARRAY_BUFFER, instance_vbo_handle_);
	glBufferData(GL_ARRAY_BUFFER, sizeof(T) * instance_array_.size(), instance_array_.data(), GL_STATIC_DRAW);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
}

template <typename T>
T &dodo::instanced::instanced_array<T>::operator[](uint index)
{
	return instance_array_[index];
}

template <typename T>
std::vector<T>& dodo::instanced::instanced_array<T>::instance_data()
{
	return instance_array_;
}

template <typename T>
typename std::vector<T>::iterator dodo::instanced::instanced_array<T>::begin()
{
	return instance_array_.begin();
}

template <typename T>
typename std::vector<T>::iterator dodo::instanced::instanced_array<T>::end()
{
	return instance_array_.end();
}


template <typename V, typename I>
dodo::instanced::instanced_mesh<V, I>::instanced_mesh(size_t instance_count) : dodo::mesh<V>(), instanced_array<I>(instance_count)
{
	instanced_array<I>::bind(this);
}
template <typename V, typename I>
dodo::instanced::instanced_mesh<V, I>::instanced_mesh(dodo::mesh<V> &&mesh, size_t instance_count)
	: dodo::mesh<V>(std::move(mesh)), instanced_array<I>(instance_count)
{
	instanced_array<I>::bind(this);
}
template <typename V, typename I>
dodo::instanced::instanced_mesh<V, I>::instanced_mesh(const instanced_mesh<V, I> &other)
	: dodo::mesh<V>(other), instanced_array<I>(other)
{
	draw_amount_ = other.draw_amount_;
	instanced_array<I>::bind(this);
}
template <typename V, typename I>
dodo::instanced::instanced_mesh<V, I>::instanced_mesh(instanced_mesh<V, I> &&other) noexcept
	: dodo::mesh<V>(std::move(other)), instanced_array<I>(std::move(other))
{
	draw_amount_ = other.draw_amount_;
}
template <typename V, typename I>
dodo::instanced::instanced_mesh<V, I> &dodo::instanced::instanced_mesh<V, I>::operator=(const instanced_mesh<V, I> &other)
{
	draw_amount_ = other.draw_amount_;
	dodo::mesh<V>::operator=(other);
	instanced_array<I>::operator=(other);
	return *this;
}
template <typename V, typename I>
dodo::instanced::instanced_mesh<V, I> &dodo::instanced::instanced_mesh<V, I>::operator=(instanced_mesh<V, I> &&other) noexcept
{
	draw_amount_ = other.draw_amount_;
	dodo::mesh<V>::operator=(std::move(other));
	instanced_array<I>::operator=(std::move(other));
	return *this;
}

template <typename V, typename I>
void dodo::instanced::instanced_mesh<V, I>::draw(GLenum ignored) const
{
	dodo::mesh<V>::draw_instanced(instanced_array<I>::instance_array_.size() < draw_amount_
					   ? instanced_array<I>::instance_array_.size()
					   : draw_amount_);
}

template <typename V, typename I>
void dodo::instanced::instanced_mesh<V, I>::set_draw_amount(uint amount)
{
	draw_amount_ = amount;
}
