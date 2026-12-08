// 海酷拼音 Haiku Pinyin for Linux: the candidate window on CuteFish.
#pragma once

#include <sys/stat.h>

#include <string>

namespace fcitx {
class Instance;
}

// Fcitx5 draws the candidate window itself (its classicui addon, from a
// theme). On CuteFish the addon writes a theme that looks like CuteFish's
// own popups, a light and a dark one, in the user's Fcitx5 data directory,
// and selects them: rounded, its neutral greys, the accent color on the
// chosen candidate, its UI font. The compositor gives an input method's
// popup no corners or shadow, so the theme draws both. Fcitx5 follows the
// light / dark setting through the desktop portal; the accent and the font
// are read again whenever CuteFish's settings file changes.
//
// A theme the user picked is left alone. Off CuteFish (another desktop on
// the same account), Fcitx5's own default comes back.
class CuteFishTheme {
public:
	explicit CuteFishTheme(fcitx::Instance* instance);

	// Cheap when nothing changed: call it as an input context takes focus.
	void Update();

private:
	fcitx::Instance* fInstance;
	struct timespec fSettingsTime = {};
	std::string fWritten;	// the appearance the theme files were made for
};
