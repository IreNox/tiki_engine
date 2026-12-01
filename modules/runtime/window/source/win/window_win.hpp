#pragma once

#include "tiki/base/memory.hpp"

#include <windows.h>

namespace tiki
{
	class Window;

	typedef bool( *WindowMessageHandlerFunc )(void* pUserData, UINT message, WPARAM wParam, LPARAM lParam);

	enum WindowMessageHandler
	{
		WindowMessageHandler_Window,
		WindowMessageHandler_InputSystem,
		WindowMessageHandler_GraphicsSystem,

		WindowMessageHandler_Count
	};

	struct WindowUserData
	{
		WindowUserData()
		{
			for( uint i = 0u; i < TIKI_COUNT( apUserData ); ++i )
			{
				apUserData[ i ]			= nullptr;
				apHandlerFunction[ i ]	= nullptr;
			}
		}

		void*						apUserData[ WindowMessageHandler_Count ];
		WindowMessageHandlerFunc	apHandlerFunction[ WindowMessageHandler_Count ];
	};

	struct WindowPlatformData
	{
		WindowPlatformData()
		{
			windowHandle = nullptr;
		}

		HWND				windowHandle;

		WindowUserData		userData;
	};

	class WindowPlatform
	{
	public:

		static bool			handleWindowMessage( Window& mainWindow, UINT message, WPARAM wParam, LPARAM lParam );

	};
}
