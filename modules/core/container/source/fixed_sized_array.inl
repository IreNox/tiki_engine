#pragma once

#include "tiki/base/assert.hpp"

namespace tiki
{
	template< typename T, uintsize TCapacity >
	TIKI_FORCE_INLINE FixedSizedArray< T, TCapacity >::FixedSizedArray()
		: m_count( 0u )
	{
	}

	template< typename T, uintsize TCapacity >
	TIKI_FORCE_INLINE FixedSizedArray< T, TCapacity >::~FixedSizedArray()
	{
		m_count = 0u;
	}

	template< typename T, uintsize TCapacity >
	TIKI_FORCE_INLINE void FixedSizedArray< T, TCapacity >::create( ConstReference initValue, uintsize count /*= TCapacity */ )
	{
		TIKI_ASSERT( count <= TCapacity );

		for (uintsize i = 0u; i < count; ++i)
		{
			m_aData[ i ] = initValue;
		}
		m_count = count;
	}

	template< typename T, uintsize TCapacity >
	TIKI_FORCE_INLINE void FixedSizedArray< T, TCapacity >::create( ConstIterator pInitData, uintsize count )
	{
		TIKI_ASSERT( count <= TCapacity );

		for (uintsize i = 0u; i < count; ++i)
		{
			m_aData[ i ] = pInitData[ i ];
		}
		m_count = count;
	}

	template< typename T, uintsize TCapacity >
	TIKI_FORCE_INLINE void FixedSizedArray< T, TCapacity >::clear()
	{
		m_count = 0u;
	}

	template< typename T, uintsize TCapacity >
	TIKI_FORCE_INLINE T& FixedSizedArray< T, TCapacity >::push()
	{
		TIKI_ASSERT( m_count < TCapacity );
		return m_aData[ m_count++ ];
	}

	template< typename T, uintsize TCapacity >
	TIKI_FORCE_INLINE T& FixedSizedArray< T, TCapacity >::push( ConstReference value )
	{
		TIKI_ASSERT( m_count < TCapacity );
		return m_aData[ m_count++ ] = value;
	}

	template< typename T, uintsize TCapacity >
	TIKI_FORCE_INLINE T* FixedSizedArray< T, TCapacity >::pushRange( uintsize count )
	{
		TIKI_ASSERT( count >= 1u );
		TIKI_ASSERT( m_count + count <= TCapacity );

		const uintsize currentCount = m_count;
		m_count += count;

		return &m_aData[ currentCount ];
	}

	template< typename T, uintsize TCapacity >
	TIKI_FORCE_INLINE T* FixedSizedArray< T, TCapacity >::pushRange( ConstIterator pData, uintsize count )
	{
		TIKI_ASSERT( count >= 1u );
		TIKI_ASSERT( m_count + count <= TCapacity );

		const uintsize currentCount = m_count;
		for (uintsize i = 0u; i < count; ++i)
		{
			m_aData[ m_count++ ] = pData[ i ];
		}

		return &m_aData[ currentCount ];
	}

	template< typename T, uintsize TCapacity >
	TIKI_FORCE_INLINE bool FixedSizedArray< T, TCapacity >::pop( Reference value )
	{
		if ( isEmpty() )
		{
			return false;
		}

		value = m_aData[ --m_count ];
		return true;
	}

	template< typename T, uintsize TCapacity >
	TIKI_FORCE_INLINE void FixedSizedArray< T, TCapacity >::removeUnsortedByIndex( uintsize index )
	{
		TIKI_ASSERT( index < m_count );
		m_aData[ index ] = m_aData[ --m_count ];
	}

	template< typename T, uintsize TCapacity >
	TIKI_FORCE_INLINE bool FixedSizedArray< T, TCapacity >::removeUnsortedByValue( ConstReference value )
	{
		for (uintsize i = 0u; i < m_count; ++i)
		{
			if ( m_aData[ i ] == value )
			{
				removeUnsortedByIndex( i );
				return true;
			}
		}

		return false;
	}

	template< typename T, uintsize TCapacity >
	TIKI_FORCE_INLINE uintsize FixedSizedArray< T, TCapacity >::getIndexOfIterator( ConstIterator pValue ) const
	{
		TIKI_ASSERT( pValue >= m_aData );
		TIKI_ASSERT( pValue < getEnd() );

		return pValue - m_aData;
	}

	template< typename T, uintsize TCapacity >
	TIKI_FORCE_INLINE uintsize FixedSizedArray< T, TCapacity >::getIndexOfValue( ConstReference value ) const
	{
		for (uintsize i = 0u; i < m_count; ++i)
		{
			if ( m_aData[ i ] == value )
			{
				return i;
			}
		}

		return TIKI_SIZE_T_MAX;
	}

	template< typename T, uintsize TCapacity >
	TIKI_FORCE_INLINE T& FixedSizedArray< T, TCapacity >::operator[]( uintsize index )
	{
		TIKI_ASSERT( index < m_count );
		return m_aData[ index ];
	}

	template< typename T, uintsize TCapacity >
	TIKI_FORCE_INLINE const T& FixedSizedArray< T, TCapacity >::operator[]( uintsize index ) const
	{
		TIKI_ASSERT( index < m_count );
		return m_aData[ index ];
	}

	template< typename T, uintsize TCapacity >
	TIKI_FORCE_INLINE Slice< T > FixedSizedArray< T, TCapacity >::toSlice()
	{
		return Slice< T >( m_aData, &m_count, TCapacity );
	}

	template< typename T, uintsize TCapacity >
	TIKI_FORCE_INLINE ArrayView< T > FixedSizedArray< T, TCapacity >::toArrayView() const
	{
		return ArrayView< T >( m_aData, m_count );
	}
}
