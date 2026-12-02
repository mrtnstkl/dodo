#pragma once

#include <memory>
#include "Dodo.h"
#include "GLFW/glfw3.h"
#include "Texture.h"

typedef unsigned int uint;


namespace dodo::framebuffer
{

	class renderbuffer
	{
		GLuint handle_;
		GLenum format_;

		uint height_;
		uint width_;

		void init();

	public:
		renderbuffer(uint width, uint height, GLenum format);

		renderbuffer(const renderbuffer& other) = delete;

		renderbuffer(renderbuffer&& other) noexcept;

		renderbuffer& operator=(const renderbuffer& other) = delete;

		renderbuffer& operator=(renderbuffer&& other) noexcept;

		~renderbuffer();

		[[nodiscard]] GLuint handle() const;

		void bind() const;
	};

	class none;

	class framebuffer_base
	{
	protected:
		framebuffer_base() = default;
	public:
		virtual GLuint handle() const = 0;
		virtual uint width() const = 0;
		virtual uint height() const = 0;

		virtual ~framebuffer_base();
		framebuffer_base(framebuffer_base&& other) noexcept;
		framebuffer_base& operator=(framebuffer_base&& other) noexcept;

		/**
		 * \brief	Binds the framebuffer.
		 */
		void bind(GLenum target = GL_FRAMEBUFFER) const;

		void blit_to(framebuffer_base& other, GLbitfield buffer = GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	};

	template <typename C = none, typename D = none>
	class framebuffer : public framebuffer_base
	{
		static_assert(std::is_same_v<C, texture> || std::is_same_v<C, renderbuffer> || std::is_same_v<C, none>,
			"C must be of type texture, renderbuffer, or none");
		static_assert(std::is_same_v<D, texture> || std::is_same_v<D, renderbuffer> || std::is_same_v<D, none>,
			"D must be of type texture, renderbuffer, or none");

		GLuint framebuffer_handle_;

		uint width_, height_;

		GLenum color_format_;
		GLenum depth_format_;
		GLenum color_type_;
		GLenum depth_type_;

		std::shared_ptr<C> color_;
		std::shared_ptr<D> depth_;

		friend class framebuffer<none, none>;
		friend class framebuffer<none, texture>;
		friend class framebuffer<none, renderbuffer>;
		friend class framebuffer<texture, none>;
		friend class framebuffer<renderbuffer, none>;

	public:
		framebuffer(uint width, uint height,
		            GLenum color_format = GL_RGB, GLenum depth_format = GL_DEPTH_COMPONENT,
		            GLenum color_type = GL_UNSIGNED_BYTE, GLenum depth_type = GL_FLOAT);

		framebuffer(const framebuffer& other) = delete;

		framebuffer(framebuffer&& other) noexcept;

		framebuffer& operator=(const framebuffer& other) = delete;

		framebuffer& operator=(framebuffer&& other) noexcept;

		~framebuffer();

		GLuint handle() const override;
		uint width() const override;
		uint height() const override;

		const C& color() const;

		/**
		 * \brief	Returns a shared pointer to the color buffer.
		 */
		std::shared_ptr<C> color_ptr();

		const D& depth() const;

		/**
		 * \brief	Returns a shared pointer to the depth buffer.
		 */
		std::shared_ptr<D> depth_ptr();
	};


	using framebuffer_rr = framebuffer<renderbuffer, renderbuffer>;
	using framebuffer_tr = framebuffer<texture, renderbuffer>;
	using framebuffer_rt = framebuffer<renderbuffer, texture>;
	using framebuffer_tt = framebuffer<texture, texture>;


	class none
	{
	private:
		explicit none() = default;

		friend class framebuffer<none, none>;
		friend class framebuffer<none, texture>;
		friend class framebuffer<none, renderbuffer>;
		friend class framebuffer<texture, none>;
		friend class framebuffer<renderbuffer, none>;
	};


	class default_frambuffer : public framebuffer_base
	{
		GLFWwindow* window_;
		default_frambuffer(GLFWwindow* window);
	public:
		static std::shared_ptr<default_frambuffer> instance_ptr();
		static default_frambuffer &instance();
		GLuint handle() const override;
		uint width() const override;
		uint height() const override;
	};


	[[deprecated]] void bind_default(GLenum target = GL_FRAMEBUFFER);

	default_frambuffer& get_default();

	const framebuffer_base* get_bound_framebuffer(GLenum target = GL_FRAMEBUFFER);
}

#include "Framebuffer.tpp" // IWYU pragma: keep
