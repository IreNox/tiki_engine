#include "tiki/window/window.hpp"

#include "tiki/base/memory.hpp"
#include "tiki/window/window_system.hpp"

#include <windows.h>

namespace tiki
{
	namespace window
	{
		static bool				handleWindowMessage( void* pUserData, UINT message, WPARAM wParam, LPARAM lParam );
		static LRESULT CALLBACK	windowProc( HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam );
	}

	static bool window::handleWindowMessage( void* pUserData, UINT message, WPARAM wParam, LPARAM lParam )
	{
		Window& window = *(Window*)pUserData;
		return WindowPlatform::handleWindowMessage( window, message, wParam, lParam );
	}

	LRESULT CALLBACK window::windowProc( HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam )
	{
		WindowUserData* pUserData = (WindowUserData*)GetWindowLongPtr( hWnd, GWLP_USERDATA );
		if( pUserData == nullptr )
		{
			if( message == WM_NCCREATE && lParam != 0 )
			{
				const CREATESTRUCT* pCreationParameters = (const CREATESTRUCT*)lParam;
				pUserData = (WindowUserData*)pCreationParameters->lpCreateParams;
				SetWindowLongPtr( hWnd, GWLP_USERDATA, (LONG_PTR)pUserData );
			}
		}

		if( pUserData != nullptr )
		{
			for( uint i = 0u; i < TIKI_COUNT( pUserData->apHandlerFunction ); ++i )
			{
				if( pUserData->apHandlerFunction[ i ] != nullptr )
				{
					if( pUserData->apHandlerFunction[ i ]( pUserData->apUserData[ i ], message, wParam, lParam ) )
					{
						return 0u;
					}
				}
			}
		}

		return DefWindowProc( hWnd, message, wParam, lParam );
	}

	Window::Window()
	{
	}

	Window::~Window()
	{

	}

	bool Window::create( const WindowParameters& params )
	{
		const HINSTANCE hInstance = params.instanceHandle == InvalidInstanceHandle ? GetModuleHandleA( nullptr ) : (HINSTANCE)params.instanceHandle;

		TIKI_DECLARE_STACKANDZERO( WNDCLASSEXA, win );
		win.cbSize			= sizeof( WNDCLASSEXA );
		win.hInstance		= hInstance;
		win.lpfnWndProc		= &window::windowProc;
		win.lpszClassName	= "TikiWindowClass";
		win.hbrBackground	= (HBRUSH)(COLOR_WINDOW + 1);
		win.hCursor			= LoadCursor( NULL, IDC_ARROW );

		if( params.iconId != 0 )
		{
			win.hIcon		= LoadIcon( hInstance, MAKEINTRESOURCE( params.iconId ) );
			win.hIconSm		= win.hIcon;
		}

		if( !RegisterClassExA( &win ) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS )
		{
			MessageBoxA(NULL, "Can't register Class.", params.pWindowTitle, MB_HELP);
			return false;
		}

		if( !m_eventBuffer.create( params.maxWindowEvents ) )
		{
			return false;
		}

		m_platformData.userData.apUserData[ WindowMessageHandler_Window ]		= this;
		m_platformData.userData.apHandlerFunction[ WindowMessageHandler_Window ]	= window::handleWindowMessage;

		const HWND hWnd = CreateWindowA(
			"TikiWindowClass",
			params.pWindowTitle,
			WS_OVERLAPPEDWINDOW,
			int( params.postionX ),
			int( params.postionY ),
			int( params.width ),
			int( params.height ),
			NULL,
			NULL,
			hInstance,
			&m_platformData.userData
		);

		if ( hWnd == nullptr )
		{
			m_eventBuffer.dispose();
			MessageBoxA( nullptr, "Can't create Window.", params.pWindowTitle, MB_ICONSTOP );
			return false;
		}
		m_platformData.windowHandle = hWnd;

		ShowWindow( hWnd, SW_SHOWNORMAL );
		UpdateWindow( hWnd );

		return true;
	}

	void Window::dispose()
	{
		DestroyWindow( m_platformData.windowHandle );
		m_platformData.windowHandle	= nullptr;

		m_platformData.userData.apUserData[ WindowMessageHandler_Window ]		= nullptr;
		m_platformData.userData.apHandlerFunction[ WindowMessageHandler_Window ]	= nullptr;

		m_eventBuffer.dispose();
	}

	void WindowSystem::update()
	{
		MSG msg;
		while( PeekMessage( &msg, NULL, 0U, 0U, PM_REMOVE ) )
		{
			TranslateMessage( &msg );
			DispatchMessage( &msg );
		}
	}

	WindowHandle Window::getHandle() const
	{
		return WindowHandle( m_platformData.windowHandle );
	}

	sint2 Window::getPosition() const
	{
		RECT windowRect;
		if( !GetWindowRect( m_platformData.windowHandle, &windowRect ) )
		{
			return { 0u, 0u };
		}

		return { sint32( windowRect.left ), sint32( windowRect.top ) };
	}

	uint2 Window::getSize() const
	{
		RECT windowRect;
		if( !GetWindowRect( m_platformData.windowHandle, &windowRect ) )
		{
			return { 0u, 0u };
		}

		return { uint32( windowRect.right - windowRect.left ), uint32( windowRect.bottom - windowRect.top ) };
	}

	uint2 Window::getClientSize() const
	{
		RECT rect;
		GetClientRect( m_platformData.windowHandle, &rect );

		uint2 size =
		{
			uint32( rect.right - rect.left ),
			uint32( rect.bottom - rect.top )
		};

		return size;
	}

	WindowEventBuffer& Window::getEventBuffer()
	{
		return m_eventBuffer;
	}

	/*static*/ bool WindowPlatform::handleWindowMessage( Window& window, UINT message, WPARAM wParam, LPARAM lParam )
	{
		switch( message )
		{
		case WM_CREATE:
			window.m_eventBuffer.pushEvent( WindowEventType_Create );
			return true;

		case WM_CLOSE:
			window.m_eventBuffer.pushEvent( WindowEventType_Close );
			return true;

		case WM_SIZE:
			{
				WindowEvent& event				= window.m_eventBuffer.pushEvent( WindowEventType_SizeChanged );
				event.data.sizeChanged.size.x	= LOWORD( lParam );
				event.data.sizeChanged.size.y	= HIWORD( lParam );
			}
			return true;

		default:
			break;
		}

		return false;
	}
}
