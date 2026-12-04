#include "UIText.h"

#include <cctype>

namespace haikupinyin {


UILanguage
UILanguageFor(std::string_view locale)
{
	std::string name;
	for (char c : locale)
		name += c == '-' ? '_' : char(tolower((unsigned char)c));
	if (name.compare(0, 2, "zh") != 0 || (name.size() > 2 && name[2] != '_'
			&& name[2] != '.' && name[2] != '@')) {
		return UILanguage::kEnglish;
	}
	// The script, when it's named, decides; else the region.
	if (name.find("_hans") != std::string::npos)
		return UILanguage::kSimplified;
	if (name.find("_hant") != std::string::npos)
		return UILanguage::kTraditional;
	for (const char* region : {"_tw", "_hk", "_mo"}) {
		size_t at = name.find(region);
		if (at != std::string::npos && (at + 3 == name.size()
				|| !isalpha((unsigned char)name[at + 3]))) {
			return UILanguage::kTraditional;
		}
	}
	return UILanguage::kSimplified;
}


std::string
UIText(UILanguage language, const Converter* traditional,
	std::string_view english, std::string_view simplified)
{
	switch (language) {
		case UILanguage::kEnglish:
			return std::string(english);
		case UILanguage::kSimplified:
			return std::string(simplified);
		case UILanguage::kTraditional:
			break;
	}
	return traditional != nullptr ? traditional->Convert(simplified)
		: std::string(simplified);
}

}	// namespace haikupinyin
