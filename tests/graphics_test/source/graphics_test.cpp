#include "graphics_test.hpp"

namespace tiki
{
	bool GraphicsTest::create()
	{
		WindowParameters winParams;
		winParams.pWindowTitle	= "graphics_test";
		winParams.width			= 1280u;
		winParams.height		= 720u;
		winParams.postionX		= 400u;
		winParams.postionY		= 200u;

		m_window = m_windows.createWindow( winParams );
		if( !m_window )
		{
			return false;
		}

		GraphicsSystemParameters graphicsParams;
		graphicsParams.backBufferFormat		= PixelFormat_R8G8B8A8;
		graphicsParams.backBufferWidth		= 1280u;
		graphicsParams.backBufferHeight		= 720u;
		graphicsParams.pWindowHandle		= m_window->getHandle();

		if( !m_graphics.create( graphicsParams ) )
		{
			return false;
		}

		return true;
	}

	void GraphicsTest::dispose()
	{
		m_graphics.dispose();
		m_windows.destroyWindow( *m_window );
		m_window = nullptr;
	}

	void GraphicsTest::update()
	{

	}

	void GraphicsTest::render()
	{

	}
}
