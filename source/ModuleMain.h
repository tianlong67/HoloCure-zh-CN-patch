#pragma once
#include <YYToolkit/YYTK_Shared.hpp>
#include <CallbackManager/CallbackManagerInterface.h>
#include <algorithm>
#include <fstream>
#include <iostream>

#define VERSION_NUM "v1.1.1"
#define MODNAME "Holocure Language Pack Mod " VERSION_NUM 

extern CallbackManagerInterface* callbackManagerInterfacePtr;
extern YYTKInterface* g_ModuleInterface;
extern YYRunnerInterface g_RunnerInterface;

extern std::ofstream outFile;
extern PFUNC_YYGMLScript origScribbleFontAddFromProjectScript;
extern PFUNC_YYGMLScript origFoodRecipesScript;

extern TRoutine origDrawTextFunc;
extern TRoutine origDrawTextColorFunc;
extern TRoutine origDrawTextExtColorFunc;
extern TRoutine origDrawTextExtFunc;
extern TRoutine origDrawTextTransformedFunc;
extern TRoutine origDrawTextExtTransformedFunc;
extern TRoutine origDrawTextTransformedColorFunc;
extern TRoutine origDrawTextExtTransformedColorFunc;
extern TRoutine origDrawTextColourFunc;
extern TRoutine origDrawTextExtColourFunc;
extern TRoutine origDrawTextTransformedColourFunc;
extern TRoutine origDrawTextExtTransformedColourFunc;

extern int objTextControllerIndex;
extern int jpFont;

// GameMaker's draw_text* builtins accept numbers as well as strings. Numeric
// RValues must be converted with ToString(), never discarded: the casino bet
// panel passes its amount, minimum and maximum as numbers.
inline std::string DrawArgumentToText(const RValue& value)
{
	switch (value.m_Kind)
	{
	case VALUE_STRING:
	case VALUE_REAL:
	case VALUE_INT32:
	case VALUE_INT64:
	case VALUE_BOOL:
		return value.ToString();
	default:
		return "";
	}
}

// Fusion Pixel has a taller/lower glyph body than the game's built-in fonts.
// Raise custom-language text so underlines and UI separator rules sit below it.
constexpr double LANGUAGE_TEXT_Y_OFFSET = 4.0;

inline bool ShouldRaiseBaseline(const std::string& originalText)
{
	// The casino bet panel draws every wager digit and both limits as plain
	// decimal numbers ("1", "10", "1000", etc.). They sit beside already-native
	// digits and labels in fixed controls, so raising only some of them makes
	// the row visibly uneven. Formatted HUD values such as "123 / 123", "+60%"
	// and "00:19" still contain symbols and keep their anti-overlap raise.
	if (!originalText.empty() &&
		std::all_of(originalText.begin(), originalText.end(), [](unsigned char c) { return c >= '0' && c <= '9'; }))
		return false;

	// These strings are vertically centred inside fixed rectangles. Raising them
	// makes them visibly drift toward the top border, so keep their native origin.
	// Match substrings because some widgets pass padding or colour markup around
	// the visible TextContainer value.
	static const char* kCenteredUiMarkers[] = {
		"Inventory", "Build Mode", "Settings", "Quit to Title",
		"Bet -", "Minimum Bet:", "Maximum Bet:", "Reset", "Confirm Bet",
		// TextContainer values arrive at the draw hooks already translated.
		"\xE8\x83\x8C\xE5\x8C\x85",
		"\xE5\xBB\xBA\xE9\x80\xA0\xE6\xA8\xA1\xE5\xBC\x8F",
		"\xE8\xAE\xBE\xE7\xBD\xAE",
		"\xE8\xBF\x94\xE5\x9B\x9E\xE6\xA0\x87\xE9\xA2\x98",
		"\xE4\xB8\x8B\xE6\xB3\xA8\xEF\xBC\x9A",
		"\xE6\x9C\x80\xE4\xBD\x8E\xEF\xBC\x9A",
		"\xE6\x9C\x80\xE9\xAB\x98\xEF\xBC\x9A",
		"\xE9\x87\x8D\xE7\xBD\xAE",
		"\xE7\xA1\xAE\xE8\xAE\xA4\xE4\xB8\x8B\xE6\xB3\xA8",
		"\xE4\xB8\x8B\xE6\xB3\xA8\x20\x2D",
		"\xE6\x9C\x80\xE4\xBD\x8E\xE4\xB8\x8B\xE6\xB3\xA8\xEF\xBC\x9A",
		"\xE6\x9C\x80\xE9\xAB\x98\xE4\xB8\x8B\xE6\xB3\xA8\xEF\xBC\x9A"
	};
	for (const char* marker : kCenteredUiMarkers)
	{
		if (originalText.find(marker) != std::string::npos) return false;
	}
	// Casino bet digits and +/- quick buttons are also centred in fixed boxes.
	if (originalText == "0" || originalText == "+10" || originalText == "+100" || originalText == "+1000")
		return false;
	return LANGUAGE_TEXT_Y_OFFSET != 0.0;
}

inline void ReplaceAllSubstrings(std::string& text, const std::string& from, const std::string& to)
{
	if (from.empty()) return;
	size_t position = 0;
	while ((position = text.find(from, position)) != std::string::npos)
	{
		text.replace(position, from.size(), to);
		position += to.size();
	}
}

// Holo House and similar systems compose text at runtime instead of reading a
// complete value from TextContainer. With the translation mapped onto the
// native `eng` slot those strings fall back to English; translate the known
// fragments here so notifications stay readable.
inline std::string TranslateDynamicTextFragments(std::string text)
{
	ReplaceAllSubstrings(text, " has arrived!", " \xE6\x9D\xA5\xE4\xBA\x86\xEF\xBC\x81");
	ReplaceAllSubstrings(text, " has left.", " \xE7\xA6\xBB\xE5\xBC\x80\xE4\xBA\x86\xE3\x80\x82");
	ReplaceAllSubstrings(text, " watered some crops.", " \xE7\xBB\x99\xE5\x86\x9C\xE4\xBD\x9C\xE7\x89\xA9\xE6\xB5\x87\xE6\xB0\xB4\xE4\xBA\x86\xE3\x80\x82");
	ReplaceAllSubstrings(text, " lost all their UsaChips and ran home crying.", " \xE8\xBE\x93\xE5\x85\x89\xE4\xBA\x86\xE6\x89\x80\xE6\x9C\x89\xE5\x85\x94\xE7\x94\xB0\xE7\xAD\xB9\xE7\xA0\x81\xEF\xBC\x8C\xE5\x93\xAD\xE7\x9D\x80\xE8\xB7\x91\xE5\x9B\x9E\xE5\xAE\xB6\xE4\xBA\x86\xE3\x80\x82");
	ReplaceAllSubstrings(text, " fished up [c_yellow]", " \xE9\x92\x93\xE5\x88\xB0\xE4\xBA\x86[c_yellow]");
	ReplaceAllSubstrings(text, " RANK UP!!!", " \xE5\x8D\x87\xE9\x98\xB6\xEF\xBC\x81\xEF\xBC\x81\xEF\xBC\x81");
	ReplaceAllSubstrings(text, " UNLOCKED!!!", " \xE5\xB7\xB2\xE8\xA7\xA3\xE9\x94\x81\xEF\xBC\x81\xEF\xBC\x81\xEF\xBC\x81");
	ReplaceAllSubstrings(text, "CONGRATULATIONS!!!", "\xE6\x81\xAD\xE5\x96\x9C\xEF\xBC\x81\xEF\xBC\x81\xEF\xBC\x81");
	ReplaceAllSubstrings(text, "OUTFIT GET!!!", "\xE8\x8E\xB7\xE5\xBE\x97\xE6\x9C\x8D\xE8\xA3\x85\xEF\xBC\x81\xEF\xBC\x81\xEF\xBC\x81");
	return text;
}

template<typename... Args>
void LogPrint(AurieLogSeverity severity, const char* LogFormat, Args... args)
{
	callbackManagerInterfacePtr->LogToFile(MODNAME, LogFormat, args...);
	DbgPrintEx(severity, LogFormat, args...);
}
