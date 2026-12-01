#include "tiki/window/window_system.hpp"
#include "tiki/base/memory.hpp"

namespace tiki
{
	WindowSystem::~WindowSystem()
	{
		while( !m_windows.isEmpty() )
		{
			destroyWindow( *m_windows.getLast() );
		}
	}

	Window* WindowSystem::createWindow( const WindowParameters& params )
	{
		if( params.maxWindowEvents == 0u )
		{
			return nullptr;
		}

		Window* pWindow = TIKI_NEW( Window );
		if( !pWindow->create( params ) )
		{
			TIKI_DELETE( pWindow );
			return nullptr;
		}

		m_windows.add( pWindow );
		return pWindow;
	}

	void WindowSystem::destroyWindow( Window& window )
	{
		if( m_windows.removeSortedByValue( &window ) )
		{
			window.dispose();
			TIKI_DELETE( &window );
		}
	}
}
