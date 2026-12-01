#pragma once

#include "tiki/base/types.hpp"
#include "tiki/container/queue.hpp"
#include "tiki/window/window_event.hpp"

namespace tiki
{
	class WindowEventBuffer
	{
	public:

		bool						create( uintsize maxEventCount );
		void						dispose();

		bool						popEvent( WindowEvent& targetEvent );
		WindowEvent&				pushEvent( WindowEventType type );

		uintsize					getEventCount() const;

	private:

		typedef Queue< WindowEvent > WindowEventArray;

		WindowEventArray			m_events;
	};
}
