#pragma once

#include "tiki/base/types.hpp"

namespace tiki
{
	template< class T >
	class DynamicQueue : NonCopyable
	{
	public:

						DynamicQueue();
						~DynamicQueue();

		void			dispose();

		bool			isEmpty() const;
		bool			hasElements() const;
		uintsize			getLength() const;
		uintsize			getCapacity() const;

		void			clear();
		void			reserve( uintsize size );

		T&				pushBack();
		void			pushBack( const T& value );

		void			popFront();
		bool			tryPopFront( T& target );

		T&				getFront();
		const T&		getFront() const;

		T&				operator[]( uintsize index );
		const T&		operator[]( uintsize index ) const;

	private:

		T*				m_pData		= nullptr;
		uintsize			m_top		= 0u;
		uintsize			m_bottom	= 0u;
		uintsize			m_length	= 0u;
		uintsize			m_capacity	= 0u;

		void			checkCapacity( uintsize capacity );
	};
}

#include "../../../source/dynamic_queue.inl"
