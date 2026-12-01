#pragma once

#include "tiki/container/list.hpp"
#include "tiki/window/window.hpp"

namespace tiki
{
	class WindowSystem
	{
		TIKI_NONCOPYABLE_CLASS( WindowSystem );

	public:

						WindowSystem() = default;
						~WindowSystem();

		Window*			createWindow( const WindowParameters& params );
		void			destroyWindow( Window& window );
		void			update();

	private:

		List< Window* >	m_windows;
	};
}
