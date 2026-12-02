#pragma once
#include "Framebuffer.h"

template <typename C, typename D>
dodo::framebuffer::framebuffer<C, D>::framebuffer(uint width, uint height, GLenum color_format, GLenum depth_format, GLenum color_type,
                               GLenum depth_type)
	: width_(width), height_(height),
	  color_format_(color_format), depth_format_(depth_format),
	  color_type_(color_type), depth_type_(depth_type),
	  color_([&]
	  {
		  if constexpr (std::is_same_v<C, texture>)
			  return std::make_shared<texture>(texture::create_tex_image_2d(GL_TEXTURE_2D, color_format, width, height, color_format, color_type));
		  else if constexpr (std::is_same_v<C, renderbuffer>)
			  return std::make_shared<renderbuffer>(width, height, color_format);
		  else
			  return std::shared_ptr<none>(new none);
	  }()),
	  depth_([&]
	  {
		  if constexpr (std::is_same_v<D, texture>)
			  return std::make_shared<texture>(texture::create_tex_image_2d(GL_TEXTURE_2D, depth_format, width, height, depth_format, depth_type));
		  else if constexpr (std::is_same_v<D, renderbuffer>)
			  return std::make_shared<renderbuffer>(width, height, depth_format);
		  else
			  return std::shared_ptr<none>(new none);
	  }())
{
	glGenFramebuffers(1, &framebuffer_handle_);
	glBindFramebuffer(GL_FRAMEBUFFER, framebuffer_handle_);

	const GLenum depth_attachment = (depth_type == GL_DEPTH24_STENCIL8 || depth_type == GL_DEPTH32F_STENCIL8
		                                 ? GL_DEPTH_STENCIL_ATTACHMENT
		                                 : GL_DEPTH_ATTACHMENT);

	if constexpr (std::is_same_v<C, texture>)
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, color_->handle(), 0);
	else if constexpr (std::is_same_v<C, renderbuffer>)
		glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, color_->handle());
	else
	{
		glDrawBuffer(GL_NONE);
		glReadBuffer(GL_NONE);
	}

	if constexpr (std::is_same_v<D, texture>)
		glFramebufferTexture2D(GL_FRAMEBUFFER, depth_attachment, GL_TEXTURE_2D, depth_->handle(), 0);
	else if constexpr (std::is_same_v<D, renderbuffer>)
		glFramebufferRenderbuffer(GL_FRAMEBUFFER, depth_attachment, GL_RENDERBUFFER, depth_->handle());


	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

template <typename C, typename D>
dodo::framebuffer::framebuffer<C, D>::framebuffer(framebuffer&& other) noexcept
	: framebuffer_handle_(other.framebuffer_handle_),
	  width_(other.width_),
	  height_(other.height_),
	  color_format_(other.color_format_),
	  depth_format_(other.depth_format_),
	  color_type_(other.color_type_),
	  depth_type_(other.depth_type_),
	  color_(std::move(other.color_)),
	  depth_(std::move(other.depth_))
{
	other.framebuffer_handle_ = 0;
}

template <typename C, typename D>
dodo::framebuffer::framebuffer<C, D>& dodo::framebuffer::framebuffer<C, D>::operator=(framebuffer&& other) noexcept
{
	if (this == &other)
		return *this;
	glDeleteFramebuffers(1, &framebuffer_handle_);
	framebuffer_handle_ = other.framebuffer_handle_;
	width_ = other.width_;
	height_ = other.height_;
	color_format_ = other.color_format_;
	depth_format_ = other.depth_format_;
	color_type_ = other.color_type_;
	depth_type_ = other.depth_type_;
	color_ = std::move(other.color_);
	depth_ = std::move(other.depth_);

	other.framebuffer_handle_ = 0;

	return *this;
}

template <typename C, typename D>
dodo::framebuffer::framebuffer<C, D>::~framebuffer()
{
	glDeleteFramebuffers(1, &framebuffer_handle_);
}

template <typename C, typename D>
GLuint dodo::framebuffer::framebuffer<C, D>::handle() const
{
	return framebuffer_handle_;
}

template <typename C, typename D>
uint dodo::framebuffer::framebuffer<C, D>::width() const
{
	return width_;
}

template <typename C, typename D>
uint dodo::framebuffer::framebuffer<C, D>::height() const
{
	return height_;
}

template <typename C, typename D>
const C& dodo::framebuffer::framebuffer<C, D>::color() const
{
	return *color_;
}

template <typename C, typename D>
std::shared_ptr<C> dodo::framebuffer::framebuffer<C, D>::color_ptr()
{
	return color_;
}

template <typename C, typename D>
const D& dodo::framebuffer::framebuffer<C, D>::depth() const
{
	return *depth_;
}

template <typename C, typename D>
std::shared_ptr<D> dodo::framebuffer::framebuffer<C, D>::depth_ptr()
{
	return depth_;
}
