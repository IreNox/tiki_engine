#pragma once

#include "tiki/graphics/graphics_system.hpp"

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

		GraphicsSystem	m_graphics;
	};
}