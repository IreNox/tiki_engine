#include "tiki/window/window_event_buffer.hpp"

namespace tiki
{
	bool WindowEventBuffer::create( uintsize maxEventCount )
	{
		return maxEventCount > 0u && maxEventCount < uintsize( -1 ) && m_events.create( maxEventCount + 1u );
	}

	void WindowEventBuffer::dispose()
	{
		m_events.dispose();
	}

	bool WindowEventBuffer::popEvent( WindowEvent& targetEvent )
	{
		return m_events.pop( targetEvent );
	}

	WindowEvent& WindowEventBuffer::pushEvent( WindowEventType type )
	{
		if ( m_events.getCount() > 0u && ( m_events.getBottom().type == type || m_events.isFull() ) )
		{
			WindowEvent& event	= m_events.getBottom();
			event.type			= type;

			return event;
		}

		WindowEvent& event	= m_events.push();
		event.type			= type;

		return event;
	}

	uintsize WindowEventBuffer::getEventCount() const
	{
		return m_events.getCount();
	}
}