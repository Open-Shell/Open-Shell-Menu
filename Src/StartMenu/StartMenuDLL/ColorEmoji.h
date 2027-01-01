// ColorEmoji.h - draws the emojis of the taskbar text in color

#pragma once

#include <uxtheme.h>

// Quick test: avoids any work for the texts without emojis. count can be -1 if the text is zero-terminated
bool MayContainEmoji( const wchar_t *text, int count );

// Draws a text like DrawThemeTextEx, but with the emojis in color. Must be called only by the taskbar thread
// Returns false if nothing was drawn (no emojis, multiple lines, right-to-left text...). The caller must use DrawThemeTextEx then
bool DrawColorEmojiText( HTHEME hTheme, HDC hdc, int iPartId, int iStateId, LPCWSTR pszText, int iCharCount, DWORD dwFlags, const RECT *pRect, const DTTOPTS *pOptions );

// Releases the images of the emojis and the Direct2D objects
void ReleaseColorEmojis( void );
