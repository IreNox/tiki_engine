#pragma once

#include "tiki/base/platform.hpp"
#include "tiki/base/types.hpp"
#include "tiki/window/window_event_buffer.hpp"

#if TIKI_ENABLED( TIKI_SDL )
#	include "../../../source/sdl/window_sdl.hpp"
#elif TIKI_ENABLED( TIKI_PLATFORM_WIN )
#	include "../../../source/win/window_win.hpp"
#else
#	error Platform not supported
#endif

#include "base.hpp"

namespace tiki
{
	struct WindowParameters
	{
		InstanceHandle	instanceHandle	= InvalidInstanceHandle;

		sint16			postionX		= 0;
		sint16			postionY		= 0;
		uint16			width			= 0u;
		uint16			height			= 0u;
		const char*		pWindowTitle	= "";

		uint			maxWindowEvents	= 32u;

#if TIKI_ENABLED( TIKI_PLATFORM_WIN )
		int				iconId			= 0;
#endif
	};

	class Window
	{
		friend class WindowPlatform;
		friend class WindowSystem;
		TIKI_NONCOPYABLE_CLASS( Window );

	public:

							Window();
							~Window();

		WindowHandle		getHandle() const;
		sint2				getPosition() const;
		uint2				getSize() const;
		uint2				getClientSize() const;
		WindowEventBuffer&	getEventBuffer();

	private:

		bool				create( const WindowParameters& params );
		void				dispose();

		WindowPlatformData	m_platformData;

		WindowEventBuffer	m_eventBuffer;
	};
}
