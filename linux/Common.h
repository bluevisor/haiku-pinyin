// 海酷拼音 Haiku Pinyin for Linux: what the IBus engine and the Fcitx5
// addon share, without either's headers. Both keep their settings and the
// words they learn in the same place, so switching frameworks keeps them.
#pragma once

#include <string>
#include <vector>

#include "../engine/Engine.h"
#include "../engine/UIText.h"

// ~/.config/haiku-pinyin ($XDG_CONFIG_HOME), made if it's missing.
std::string ConfigDirectory();
// The words it learns, in ConfigDirectory().
std::string UserDictionaryPath();
// The custom phrases, beside them.
std::string PhrasesPath();

// ConfigDirectory()/settings: options keeps its defaults for anything the
// file doesn't name.
void ReadSettings(haikupinyin::Options* options, bool* chinese);
bool WriteSettings(const haikupinyin::Options& options, bool chinese);
// Whether two sets of options would be saved the same.
bool SameSettings(const haikupinyin::Options& a, const haikupinyin::Options& b);

// Where to look for the data, in order: $HAIKU_PINYIN_DATA, then
// haiku-pinyin/ in the XDG data directories, then HP_DATADIR.
std::vector<std::string> DataDirectories();
// Loads the dictionaries from the first of those that has them, and points
// the user dictionary at UserDictionaryPath() and the custom phrases at
// PhrasesPath(), which the engine reads again as a composition starts when
// it changed.
bool LoadData(haikupinyin::Engine* engine, std::string* error);

// The language of the menus, windows and messages: the session's, as on the
// Mac, whatever 简 / 繁 typing is set to. As gettext reads it: the locale
// from LC_ALL, LC_MESSAGES or LANG, then LANGUAGE's first choice unless the
// locale is C.
haikupinyin::UILanguage SessionUILanguage();
// Words in it: the English, or the simplified Chinese, or that through
// s2t.txt from the first data directory that has it, read the first time.
std::string UI(const char* english, const char* simplified);

// CuteFish (XDG_CURRENT_DESKTOP names it): there the candidate window and
// the settings window take its look, and key hints read as on a Mac.
bool OnCuteFish();
// How a key hint names Shift: ⇧ on CuteFish, Shift elsewhere.
const char* ShiftKeyName();

// CuteFish's appearance, from [Appearance] in its services.conf, the file
// its settings service keeps; the defaults it uses for what isn't there.
struct CuteFishAppearance {
	bool dark = false;
	unsigned accent = 0x1A76FF;	// AccentColor's color, 0xRRGGBB
	std::string font = "Inter";
	double fontSize = 9;	// points
	bool coloredControls = true;	// red, yellow, green window buttons
};
std::string CuteFishSettingsPath();
CuteFishAppearance ReadCuteFishAppearance();
