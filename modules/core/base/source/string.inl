#pragma once

#include "tiki/base/assert.hpp"
#include "tiki/base/memory.hpp"

namespace tiki
{
	TIKI_FORCE_INLINE uintsize getStringSize( const char* pSource )
	{
		if( pSource == nullptr )
		{
			return 0u;
		}

		uintsize length = (uintsize)-1;
		while ( pSource[ ++length ] != '\0' );

		return length;
	}

	//TIKI_FORCE_INLINE uintsize getStringLength( const char* pSource )
	//{
	//	if( pSource == nullptr )
	//	{
	//		return 0u;
	//	}

	//	uintsize index = 0;
	//	uintsize length = 0;
	//	while ( pSource[ index ] != '\0' )
	//	{
	//		length += !(pSource[ index ] & 0x80); // wrong!
	//		index++;
	//	}

	//	return length;
	//}

	TIKI_FORCE_INLINE uintsize copyString( char* pTargetBuffer, uintsize bufferSize, const char* pSourceBuffer )
	{
		TIKI_ASSERT( pTargetBuffer != nullptr );

		uintsize length = 0u;
		if ( pSourceBuffer != nullptr )
		{
			const uintsize sourceLength = TIKI_MIN( bufferSize - 1u, getStringSize( pSourceBuffer ) );

			uint64* pTarget64 = reinterpret_cast< uint64* >( pTargetBuffer );
			const uint64* pSource64 = reinterpret_cast< const uint64* >( pSourceBuffer );

			while ( length < sourceLength )
			{
				if ( ( sourceLength -  length ) >= sizeof( uint64 ) )
				{
					const uintsize lengthOver = length / sizeof( uint64 );
					pTarget64[ lengthOver ] = pSource64[ lengthOver ];

					length += sizeof( uint64 );
				}
				else
				{
					pTargetBuffer[ length ] = pSourceBuffer[ length ];
					++length;
				}
			}
		}
		pTargetBuffer[ length ] = '\0';

		return length;
	}

	TIKI_FORCE_INLINE uintsize appendString( char* pTargetbuffer, uintsize bufferSize, const char* pSource )
	{
		const uintsize index = getStringSize( pTargetbuffer );
		return copyString( pTargetbuffer + index, bufferSize - index, pSource );
	}

	TIKI_FORCE_INLINE char* dublicateString( const char* pSource )
	{
		const uintsize sourceLength = getStringSize( pSource );

		char* pNewString = (char*)TIKI_ALLOC( sourceLength + 1u );
		copyString( pNewString, sourceLength + 1u, pSource );

		return pNewString;
	}

	TIKI_FORCE_INLINE bool isStringEmpty( const char* pString )
	{
		return pString == nullptr || pString[ 0u ] == '\0';
	}

	TIKI_FORCE_INLINE bool isStringEquals( const char* pString1, const char* pString2 )
	{
		if ( pString1 == pString2 )
		{
			return true;
		}
		else if ( pString1 == nullptr || pString2 == nullptr )
		{
			return false;
		}

		uintsize index = 0u;
		while ( pString1[ index ] != '\0' && pString2[ index ] != '\0' )
		{
			if ( pString1[ index ] != pString2[ index ] )
			{
				return false;
			}

			index++;
		}

		return pString1[ index ] == pString2[ index ] != '\0';
	}

	TIKI_FORCE_INLINE bool doesStringStartWith( const char* pString, const char* pValue )
	{
		if( pString == nullptr || pValue == nullptr )
		{
			return false;
		}
		else if( pString == pValue )
		{
			return true;
		}

		const uintsize stringLength = getStringSize( pString );
		const uintsize valueLength = getStringSize( pValue );
		if( stringLength < valueLength )
		{
			return false;
		}

		for( uintsize i = 0u; i < valueLength; ++i )
		{
			if( pString[ i ] != pValue[ i ] )
			{
				return false;
			}
		}

		return true;
	}

	TIKI_FORCE_INLINE bool doesStringEndWith( const char* pString, const char* pValue )
	{
		if( pString == nullptr || pValue == nullptr )
		{
			return false;
		}
		else if( pString == pValue )
		{
			return true;
		}

		const uintsize stringLength = getStringSize( pString );
		const uintsize valueLength = getStringSize( pValue );
		if( stringLength < valueLength )
		{
			return false;
		}

		for( uintsize i = stringLength - valueLength; i < stringLength; ++i )
		{
			if( pString[ i ] != pValue[ i ] )
			{
				return false;
			}
		}

		return true;
	}

	TIKI_FORCE_INLINE void stringReplace( char* pString, char oldChar, char newChar )
	{
		const uintsize stringSize = getStringSize( pString );
		for( uintsize i = 0u; i < stringSize; ++i )
		{
			if( pString[ i ] == oldChar )
			{
				pString[ i ] = newChar;
			}
		}
	}

	TIKI_FORCE_INLINE uintsize stringIndexOf( const char* pString, char c, uintsize index /* = 0 */ )
	{
		uintsize i = index;
		while ( pString[ i ] != '\0' )
		{
			if ( pString[ i ] == c )
			{
				return i;
			}

			i++;
		}

		return TIKI_SIZE_T_MAX;
	}

	TIKI_FORCE_INLINE uintsize stringIndexOf( const char* pString, const char* pSearch, uintsize index /*= 0*/ )
	{
		const uintsize stringLength = getStringSize( pString );
		const uintsize searchLength = getStringSize( pSearch );

		if ( searchLength > stringLength )
		{
			return TIKI_SIZE_T_MAX;
		}

		uintsize stringFoundIndex = 0u;
		uintsize stringIndex = index;
		uintsize searchIndex = 0u;
		while ( pString[ stringIndex ] != '\0' )
		{
			if ( pString[ stringIndex ] == pSearch[ searchIndex ] )
			{
				if ( searchIndex == 0u )
				{
					stringFoundIndex = stringIndex;
				}

				searchIndex++;

				if ( searchIndex == searchLength )
				{
					return stringFoundIndex;
				}
			}
			else
			{
				if ( searchIndex > 0 )
				{
					stringIndex = stringFoundIndex + 1u;
				}

				searchIndex = 0u;
			}

			stringIndex++;
		}

		return TIKI_SIZE_T_MAX;
	}

	TIKI_FORCE_INLINE uintsize stringLastIndexOf( const char* pString, char c, uintsize index /*= TIKI_SIZE_T_MAX*/ )
	{
		const uintsize stringLength = getStringSize( pString );

		index = TIKI_MIN( index, stringLength - 1 );
		while (index < stringLength)
		{
			if ( pString[ index ] == c )
			{
				return index;
			}

			index--;
		}

		return TIKI_SIZE_T_MAX;
	}

	TIKI_FORCE_INLINE uintsize stringLastIndexOf( const char* pString, const char* pSearch, uintsize index /*= TIKI_SIZE_T_MAX*/ )
	{
		const uintsize stringLength = getStringSize( pString );
		const uintsize searchLength = getStringSize( pSearch );

		const uintsize maxSearchIndex = searchLength - 1u;

		if ( searchLength > stringLength )
		{
			return TIKI_SIZE_T_MAX;
		}

		uintsize stringFoundIndex = 0u;
		uintsize stringIndex = TIKI_MIN( index, stringLength - 1 );
		uintsize searchIndex = 0u;
		while ( index < stringLength )
		{
			if ( pString[ stringIndex ] == pSearch[ searchIndex ] )
			{
				if ( searchIndex == maxSearchIndex )
				{
					stringFoundIndex = stringIndex;
				}

				searchIndex--;

				if ( searchIndex == 0u )
				{
					return stringFoundIndex;
				}
			}
			else
			{
				if ( searchIndex < maxSearchIndex )
				{
					stringIndex = stringFoundIndex - 1u;
				}

				searchIndex = maxSearchIndex;
			}

			stringIndex--;
		}

		return -1;
	}
}
