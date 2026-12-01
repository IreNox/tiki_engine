#pragma once

#include "tiki/graphics/graphics_system.hpp"
#include "tiki/window/window_system.hpp"

namespace tiki
{
	class GraphicsTest
	{
	public:

		bool			create();
		void			dispose();

		void			update();
		void			render();

	private:

		WindowSystem	m_windows;
		Window*			m_window	= nullptr;
		GraphicsSystem	m_graphics;
	};
}