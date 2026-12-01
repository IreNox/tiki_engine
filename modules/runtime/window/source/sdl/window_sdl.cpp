
#include "tiki/window/window_system.hpp"

#include "tiki/base/memory.hpp"

#include "SDL.h"
#include "SDL_syswm.h"

namespace tiki
{
	Window::Window()
	{
	}

	Window::~Window()
	{
	}
	
	bool Window::create( const WindowParameters& params )
	{
		m_platformData.pWindow = SDL_CreateWindow(
			params.pWindowTitle,
			SDL_WINDOWPOS_UNDEFINED,
			SDL_WINDOWPOS_UNDEFINED,
			int( params.width ),
			int( params.height ),
			SDL_WINDOW_SHOWN | SDL_WINDOW_INPUT_GRABBED | SDL_WINDOW_INPUT_FOCUS | SDL_WINDOW_MOUSE_FOCUS | SDL_WINDOW_RESIZABLE
		);

		if( !m_platformData.pWindow )
		{
			return false;
		}
		if( !m_eventBuffer.create( params.maxWindowEvents ) )
		{
			dispose();
			return false;
		}
		m_eventBuffer.pushEvent( WindowEventType_Create );
		return true;
	}

	void Window::dispose()
	{
		SDL_DestroyWindow( m_platformData.pWindow );
		m_platformData.pWindow = nullptr;

		m_eventBuffer.dispose();
	}

	void WindowSystem::update()
	{
	}

	void WindowSystem::processEvent( const SDL_Event& event )
	{
		for( Window* window : m_windows )
		{
			if( event.type == SDL_QUIT || (event.type == SDL_WINDOWEVENT && event.window.windowID == SDL_GetWindowID( window->m_platformData.pWindow )) )
			{
				WindowPlatform::processEvent( *window, event );
			}
		}
	}

	sint2 Window::getPosition() const
	{
		int x, y;
		SDL_GetWindowPosition( m_platformData.pWindow, &x, &y );
		return { x, y };
	}

	uint2 Window::getSize() const
	{
		return getClientSize();
	}

	WindowHandle Window::getHandle() const
	{
		SDL_SysWMinfo info;
		SDL_VERSION( &info.version );

		if ( SDL_GetWindowWMInfo( m_platformData.pWindow, &info ) )
		{
			return (WindowHandle)info.info.win.window;
		}

		return InvalidWindowHandle;
	}

	uint2 Window::getClientSize() const
	{
		int width;
		int height;
		SDL_GetWindowSize( m_platformData.pWindow, &width, &height );
				
		const uint2 size = { uint32( width ), uint32( height ) };
		return size;
	}

	WindowEventBuffer& Window::getEventBuffer()
	{
		return m_eventBuffer;
	}

	void WindowPlatform::processEvent( Window& mainWindow, const SDL_Event& sdlEvent )
	{
		switch ( sdlEvent.type )
		{
		case SDL_WINDOWEVENT:
			processWindowEvent( mainWindow.m_eventBuffer, sdlEvent.window );
			break;

		case SDL_QUIT:
			processQuitEvent( mainWindow.m_eventBuffer, sdlEvent.quit );
			break;

		default:
			break;
		}
	}

	void WindowPlatform::processWindowEvent( WindowEventBuffer& eventBuffer, const SDL_WindowEvent& windowEvent )
	{
		switch ( windowEvent.event )
		{
		case SDL_WINDOWEVENT_CLOSE:
			eventBuffer.pushEvent( WindowEventType_Close );
			break;

		case SDL_WINDOWEVENT_RESIZED:
			{
				WindowEvent& event				= eventBuffer.pushEvent( WindowEventType_SizeChanged );
				event.data.sizeChanged.size.x	= windowEvent.data1;
				event.data.sizeChanged.size.y	= windowEvent.data2;
			}
			break;

		default:
			break;
		}
	}

	void WindowPlatform::processQuitEvent( WindowEventBuffer& eventBuffer, const SDL_QuitEvent& quitEvent )
	{
		eventBuffer.pushEvent( WindowEventType_Close );
	}
}
