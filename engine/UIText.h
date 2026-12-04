// Haiku Pinyin: the language of the menus and windows. As on the Mac, it's
// the system's: English unless that's Chinese; then 简体, or 繁體 for
// Chinese as written in Taiwan, Hong Kong and Macau. What you type (the
// 简 / 繁 setting) doesn't change it.
#pragma once

#include <string>
#include <string_view>

#include "Converter.h"

namespace haikupinyin {

enum class UILanguage {
	kEnglish,
	kSimplified,
	kTraditional
};

// From a locale or language name as the system gives it: "zh_TW.UTF-8",
// "zh_Hant", "zh-Hans-CN", "en_US", "C".
UILanguage UILanguageFor(std::string_view locale);

// Words in that language: the English, the simplified Chinese, or the
// simplified Chinese through a simplified-to-traditional table (s2t.txt).
// Without the table, 繁體 shows the simplified.
std::string UIText(UILanguage language, const Converter* traditional,
	std::string_view english, std::string_view simplified);

}	// namespace haikupinyin
