#pragma once

#include "tiki/base/types.hpp"

#include <vadefs.h>

namespace tiki
{
	static const uintsize InvalidStringIndex = (uintsize)-1;

	TIKI_FORCE_INLINE uintsize	getStringSize( const char* pSource );		///< returns the string size in bytes
	//TIKI_FORCE_INLINE uintsize	getStringLength( const char* pSource );		///< returns the string length in chars(for UTF8)

	TIKI_FORCE_INLINE uintsize	copyString( char* pTargetBuffer, uintsize bufferSize, const char* pSource );
	TIKI_FORCE_INLINE uintsize	appendString( char* pTargetbuffer, uintsize bufferSize, const char* pSource );
	TIKI_FORCE_INLINE char*		dublicateString( const char* pSource );

	TIKI_FORCE_INLINE bool		isStringEmpty( const char* pString );
	TIKI_FORCE_INLINE bool		isStringEquals( const char* pString1, const char* pString2 );

	TIKI_FORCE_INLINE bool		doesStringStartWith( const char* pString, const char* pValue );
	TIKI_FORCE_INLINE bool		doesStringEndWith( const char* pString, const char* pValue );

	TIKI_FORCE_INLINE void		stringReplace( char* pString, char oldChar, char newChar );

	TIKI_FORCE_INLINE uintsize	stringIndexOf( const char* pString, char c, uintsize index = 0 );
	TIKI_FORCE_INLINE uintsize	stringIndexOf( const char* pString, const char* pSearch, uintsize index = 0 );
	TIKI_FORCE_INLINE uintsize	stringLastIndexOf( const char* pString, char c, uintsize index = TIKI_SIZE_T_MAX );
	TIKI_FORCE_INLINE uintsize	stringLastIndexOf( const char* pString, const char* pSearch, uintsize index = TIKI_SIZE_T_MAX );

	bool						convertUtf8ToWidecharString( wchar_t* pTargetBuffer, uintsize targetLengthInCharacters, const char* pSourceBuffer );
	bool						convertWidecharToUtf8String( char* pTargetBuffer, uintsize targetLengthInCharacters, const wchar_t* pSourceBuffer, uintsize length = 0u );

	void						formatStringBuffer( char* pTargetBuffer, uintsize targetLength, const char* pFormat, ... );
	void						formatStringBufferArgs( char* pTargetBuffer, uintsize targetLength, const char* pFormat, va_list args );
}

#include "../../../source/string.inl"
