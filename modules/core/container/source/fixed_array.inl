#pragma once
#ifndef __TIKI_FIXEDARRAY_INL_INCLUDED__
#define __TIKI_FIXEDARRAY_INL_INCLUDED__

namespace tiki
{
	template< typename T, uintsize TCapacity >
	TIKI_FORCE_INLINE void CopyableFixedArray< T, TCapacity >::create( ConstReference initValue, uintsize count /*= TCapacity */ )
	{
		TIKI_ASSERT( count <= TCapacity );

		for (uintsize i = 0u; i < count; ++i)
		{
			m_aData[ i ] = initValue;
		}
	}
	template< typename T, uintsize TCapacity >
	TIKI_FORCE_INLINE void CopyableFixedArray< T, TCapacity >::create( ConstIterator pInitData, uintsize count )
	{
		TIKI_ASSERT( count <= TCapacity );
		for (uintsize i = 0u; i < count; ++i)
		{
			m_aData[ i ] = pInitData[ i ];
		}
	}

	template< typename T, uintsize TCapacity >
	TIKI_FORCE_INLINE uintsize tiki::CopyableFixedArray< T, TCapacity >::getIndexOfIterator( ConstIterator pValue ) const
	{
		TIKI_ASSERT( pValue >= m_aData );
		TIKI_ASSERT( pValue < getEnd() );

		return pValue - m_aData;
	}

	template< typename T, uintsize TCapacity >
	TIKI_FORCE_INLINE uintsize CopyableFixedArray< T, TCapacity >::getIndexOfValue( ConstReference value ) const
	{
		for (uintsize i = 0u; i < TCapacity; ++i)
		{
			if ( m_aData[ i ] == value )
			{
				return i;
			}
		}

		return TIKI_SIZE_T_MAX;
	}

	template< typename T, uintsize TCapacity >
	TIKI_FORCE_INLINE T& CopyableFixedArray< T, TCapacity >::operator[]( uintsize index )
	{
		TIKI_ASSERT( index < TCapacity );

		return m_aData[ index ];
	}

	template< typename T, uintsize TCapacity >
	TIKI_FORCE_INLINE const T& CopyableFixedArray< T, TCapacity >::operator[]( uintsize index ) const
	{
		TIKI_ASSERT( index < TCapacity );

		return m_aData[ index ];
	}
}

#endif // __TIKI_FIXEDARRAY_INL_INCLUDED__
