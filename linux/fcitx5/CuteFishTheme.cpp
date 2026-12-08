// 海酷拼音 Haiku Pinyin for Linux: the candidate window on CuteFish (see
// CuteFishTheme.h). The theme's pictures are drawn here, so its accent can
// be any color and nothing new is needed to build or run.

#include "CuteFishTheme.h"

#include <fcitx-config/configuration.h>
#include <fcitx-config/rawconfig.h>
#include <fcitx/addoninstance.h>
#include <fcitx/addonmanager.h>
#include <fcitx/instance.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <vector>

#include "../Common.h"

static const char* const kLight = "haiku-pinyin-cutefish";
static const char* const kDark = "haiku-pinyin-cutefish-dark";
// Fcitx5's own, which ours replace and give back.
static const char* const kDefaultLight = "default";
static const char* const kDefaultDark = "default-dark";
static const char* const kDefaultFont = "Sans 10";
// The menu bar shows the input method's label (中) as text rather than its
// app icon; Fcitx5 draws the text in one color, so it follows dark and light.
static const char* const kTrayTextDark = "#ffffff";	// on the dark menu bar
static const char* const kTrayTextLight = "#1d1d1f";	// on the light one
static const char* const kTrayTextDefault = "#ffffff";

// The panel's shadow on each side (it falls a little), its corner radius,
// and the space from its edge to the candidates' highlight.
static const int kShadowLeft = 6, kShadowTop = 4, kShadowRight = 6,
	kShadowBottom = 8;
static const int kRadius = 10;
static const int kInset = 4;
// The chosen candidate's rounded highlight reaches this far past its text,
// its corner radius too; the text has one more pixel each side.
static const int kHighlight = 6;


// #pragma mark - pictures


struct Color {
	float r, g, b, a;
};


static Color
FromHex(unsigned rgb, float alpha = 1)
{
	return {((rgb >> 16) & 0xff) / 255.f, ((rgb >> 8) & 0xff) / 255.f,
		(rgb & 0xff) / 255.f, alpha};
}


static std::string
Hex(const Color& color)
{
	char text[10];
	snprintf(text, sizeof(text), "#%02x%02x%02x%02x",
		int(lroundf(color.r * 255)), int(lroundf(color.g * 255)),
		int(lroundf(color.b * 255)), int(lroundf(color.a * 255)));
	return text;
}


// RGBA, premultiplied while drawing.
struct Picture {
	int width, height;
	std::vector<Color> pixels;

	Picture(int w, int h) : width(w), height(h), pixels(w * h, Color{0, 0, 0, 0}) {}

	// color over the pixel, coverage of it.
	void Over(int x, int y, const Color& color, float coverage)
	{
		float a = color.a * std::clamp(coverage, 0.f, 1.f);
		if (a <= 0)
			return;
		Color& p = pixels[y * width + x];
		p.r = color.r * a + p.r * (1 - a);
		p.g = color.g * a + p.g * (1 - a);
		p.b = color.b * a + p.b * (1 - a);
		p.a = a + p.a * (1 - a);
	}

	std::string Png() const;
};


// Distance from (x, y) to a rounded rectangle's edge, less than 0 inside.
static float
RoundedBox(float x, float y, float left, float top, float right, float bottom,
	float radius)
{
	float qx = fabsf(x - (left + right) / 2) - ((right - left) / 2 - radius);
	float qy = fabsf(y - (top + bottom) / 2) - ((bottom - top) / 2 - radius);
	return hypotf(std::max(qx, 0.f), std::max(qy, 0.f))
		+ std::min(std::max(qx, qy), 0.f) - radius;
}


// How much of a pixel a shape covers, from the distance to its edge.
static float
Coverage(float distance)
{
	return std::clamp(0.5f - distance, 0.f, 1.f);
}


static float
SegmentDistance(float x, float y, float x0, float y0, float x1, float y1)
{
	float dx = x1 - x0, dy = y1 - y0;
	float t = std::clamp(((x - x0) * dx + (y - y0) * dy) / (dx * dx + dy * dy),
		0.f, 1.f);
	return hypotf(x - (x0 + t * dx), y - (y0 + t * dy));
}


static void
Append32(std::string* out, uint32_t value)
{
	for (int shift = 24; shift >= 0; shift -= 8)
		out->push_back(char((value >> shift) & 0xff));
}


static uint32_t
Crc32(const std::string& bytes, size_t start)
{
	static uint32_t sTable[256];
	static bool sMade = false;
	if (!sMade) {
		for (uint32_t n = 0; n < 256; n++) {
			uint32_t c = n;
			for (int k = 0; k < 8; k++)
				c = c & 1 ? 0xedb88320u ^ (c >> 1) : c >> 1;
			sTable[n] = c;
		}
		sMade = true;
	}
	uint32_t crc = 0xffffffffu;
	for (size_t i = start; i < bytes.size(); i++)
		crc = sTable[(crc ^ uint8_t(bytes[i])) & 0xff] ^ (crc >> 8);
	return crc ^ 0xffffffffu;
}


static void
Chunk(std::string* png, const char* type, const std::string& data)
{
	Append32(png, data.size());
	size_t start = png->size();
	png->append(type, 4);
	png->append(data);
	Append32(png, Crc32(*png, start));
}


// A PNG of the picture, its pixels stored without compression: they are
// small, and no zlib is needed.
std::string
Picture::Png() const
{
	std::string rows;
	for (int y = 0; y < height; y++) {
		rows.push_back(0);	// no filter
		for (int x = 0; x < width; x++) {
			const Color& p = pixels[y * width + x];
			float a = p.a;
			auto channel = [a](float value) {
				return char(lroundf(std::clamp(a > 0 ? value / a : 0.f, 0.f, 1.f)
					* 255));
			};
			rows.push_back(channel(p.r));
			rows.push_back(channel(p.g));
			rows.push_back(channel(p.b));
			rows.push_back(char(lroundf(std::clamp(a, 0.f, 1.f) * 255)));
		}
	}
	std::string deflate = "\x78\x01";
	uint32_t s1 = 1, s2 = 0;
	for (unsigned char c : rows) {
		s1 = (s1 + c) % 65521;
		s2 = (s2 + s1) % 65521;
	}
	for (size_t at = 0; at < rows.size() || at == 0; ) {
		size_t length = std::min<size_t>(rows.size() - at, 65535);
		bool last = at + length >= rows.size();
		deflate.push_back(last ? 1 : 0);
		deflate.push_back(char(length & 0xff));
		deflate.push_back(char(length >> 8));
		deflate.push_back(char(~length & 0xff));
		deflate.push_back(char((~length >> 8) & 0xff));
		deflate.append(rows, at, length);
		at += length;
		if (last)
			break;
	}
	Append32(&deflate, (s2 << 16) | s1);

	std::string png = "\x89PNG\r\n\x1a\n";
	std::string header;
	Append32(&header, width);
	Append32(&header, height);
	header.append("\x08\x06\x00\x00\x00", 5);	// 8-bit RGBA
	Chunk(&png, "IHDR", header);
	Chunk(&png, "IDAT", deflate);
	Chunk(&png, "IEND", "");
	return png;
}


// #pragma mark - the theme


struct Palette {
	Color panel, border, sheen, shadow, text, arrow;
};


static Palette
PaletteFor(bool dark)
{
	// CuteFish's popups and menus: white, or #2C2C2D with a faint inner
	// light in the dark.
	if (dark) {
		return {FromHex(0x2c2c2d), FromHex(0x000000, 0.55f),
			FromHex(0xffffff, 0.08f), FromHex(0x000000, 0.45f),
			FromHex(0xe6e6e8), FromHex(0xcacbce)};
	}
	return {FromHex(0xffffff), FromHex(0x000000, 0.13f), FromHex(0xffffff, 0),
		FromHex(0x000000, 0.22f), FromHex(0x262626), FromHex(0x383838)};
}


// The panel, its shadow around it: Fcitx5 stretches the middle.
static Picture
Panel(const Palette& palette)
{
	const int width = kShadowLeft + 2 * kRadius + 8 + kShadowRight;
	const int height = kShadowTop + 2 * kRadius + 8 + kShadowBottom;
	const float left = kShadowLeft, top = kShadowTop;
	const float right = width - kShadowRight, bottom = height - kShadowBottom;
	const float sigma = 2.5f, drop = 2;
	Picture picture(width, height);
	for (int y = 0; y < height; y++) {
		for (int x = 0; x < width; x++) {
			float px = x + 0.5f, py = y + 0.5f;
			float shadow = RoundedBox(px, py - drop, left, top, right, bottom,
				kRadius);
			picture.Over(x, y, palette.shadow, shadow <= 0 ? 1
				: expf(-shadow * shadow / (2 * sigma * sigma)));
			float d = RoundedBox(px, py, left, top, right, bottom, kRadius);
			picture.Over(x, y, palette.panel, Coverage(d));
			picture.Over(x, y, palette.border, Coverage(d) - Coverage(d + 1));
			picture.Over(x, y, palette.sheen, Coverage(d + 1) - Coverage(d + 2));
		}
	}
	return picture;
}


static Picture
Highlight(const Color& accent)
{
	const int size = 2 * kHighlight + 4;
	Picture picture(size, size);
	for (int y = 0; y < size; y++) {
		for (int x = 0; x < size; x++) {
			picture.Over(x, y, accent, Coverage(RoundedBox(x + 0.5f, y + 0.5f,
				0, 0, size, size, kHighlight)));
		}
	}
	return picture;
}


// The page buttons: a chevron, pointing left or right.
static Picture
Arrow(const Color& color, bool next)
{
	const int width = 16, height = 20;
	const float half = 1.6f / 2;
	Picture picture(width, height);
	float tip = next ? 10 : 6, back = next ? 6.5f : 9.5f;
	for (int y = 0; y < height; y++) {
		for (int x = 0; x < width; x++) {
			float px = x + 0.5f, py = y + 0.5f;
			float d = std::min(SegmentDistance(px, py, back, 6, tip, 10),
				SegmentDistance(px, py, tip, 10, back, 14));
			picture.Over(x, y, color, Coverage(d - half));
		}
	}
	return picture;
}


static std::string
ThemeConf(bool dark, const Palette& palette, const Color& accent)
{
	auto margin = [](const char* section, int left, int top, int right,
			int bottom) {
		return std::string("[") + section + "]\nLeft=" + std::to_string(left)
			+ "\nTop=" + std::to_string(top) + "\nRight=" + std::to_string(right)
			+ "\nBottom=" + std::to_string(bottom) + "\n\n";
	};
	const std::string text = Hex(palette.text);
	const std::string white = Hex(FromHex(0xffffff));
	const int text1 = kHighlight + 1;
	std::string conf;
	conf += "# Made by 海酷拼音 Haiku Pinyin for CuteFish; it writes this again\n"
		"# when CuteFish's accent color or font changes.\n";
	conf += "[Metadata]\n";
	conf += std::string("Name=Haiku Pinyin · CuteFish") + (dark ? " (dark)" : "")
		+ "\n";
	conf += "Version=1\nAuthor=Haiku Pinyin\n";
	conf += "Description=Like CuteFish's own popups\nScaleWithDPI=False\n\n";

	conf += "[InputPanel]\n";
	conf += "NormalColor=" + text + "\n";
	conf += "HighlightCandidateColor=" + white + "\n";
	conf += "HighlightColor=" + white + "\n";
	conf += "HighlightBackgroundColor=" + Hex(accent) + "\n";
	conf += "EnableBlur=False\n";
	conf += "FullWidthHighlight=True\n";
	conf += "PageButtonAlignment=Last Candidate\n\n";
	conf += margin("InputPanel/ContentMargin", kShadowLeft + kInset,
		kShadowTop + kInset, kShadowRight + kInset, kShadowBottom + kInset);
	conf += margin("InputPanel/TextMargin", text1, kHighlight, text1, kHighlight);
	conf += margin("InputPanel/ShadowMargin", kShadowLeft, kShadowTop,
		kShadowRight, kShadowBottom);
	conf += "[InputPanel/Background]\nImage=panel.png\n";
	conf += "Color=" + Hex(palette.panel) + "\n\n";
	conf += margin("InputPanel/Background/Margin", kShadowLeft + kRadius,
		kShadowTop + kRadius, kShadowRight + kRadius, kShadowBottom + kRadius);
	conf += "[InputPanel/Highlight]\nImage=highlight.png\n";
	conf += "Color=" + Hex(accent) + "\n\n";
	conf += margin("InputPanel/Highlight/Margin", kHighlight, kHighlight,
		kHighlight, kHighlight);
	conf += margin("InputPanel/Highlight/HighlightClickMargin", 0, 0, 0, 0);
	conf += "[InputPanel/PrevPage]\nImage=prev.png\n\n";
	conf += "[InputPanel/NextPage]\nImage=next.png\n\n";

	// The menu Fcitx5 draws for a tray icon of its own (X11 only).
	conf += "[Menu]\nNormalColor=" + text + "\n";
	conf += "HighlightCandidateColor=" + white + "\nSpacing=0\n\n";
	conf += margin("Menu/ContentMargin", kShadowLeft + kInset, kShadowTop + kInset,
		kShadowRight + kInset, kShadowBottom + kInset);
	conf += margin("Menu/TextMargin", text1, kHighlight - 2, text1, kHighlight - 2);
	conf += "[Menu/Background]\nImage=panel.png\n";
	conf += "Color=" + Hex(palette.panel) + "\n\n";
	conf += margin("Menu/Background/Margin", kShadowLeft + kRadius,
		kShadowTop + kRadius, kShadowRight + kRadius, kShadowBottom + kRadius);
	conf += "[Menu/Highlight]\nImage=highlight.png\n";
	conf += "Color=" + Hex(accent) + "\n\n";
	conf += margin("Menu/Highlight/Margin", kHighlight, kHighlight, kHighlight,
		kHighlight);
	conf += "[Menu/Separator]\nColor=" + Hex(palette.border) + "\n\n";
	return conf;
}


static std::string
ThemesDirectory()
{
	const char* data = getenv("XDG_DATA_HOME");
	std::string home = getenv("HOME") != nullptr ? getenv("HOME") : "";
	return (data != nullptr && data[0] == '/' ? std::string(data)
		: home + "/.local/share") + "/fcitx5/themes";
}


// Writes it whole or not at all: Fcitx5 may be reading it.
static bool
WriteFile(const std::string& path, const std::string& contents)
{
	std::string temporary = path + ".new";
	{
		std::ofstream file(temporary, std::ios::binary | std::ios::trunc);
		file << contents;
		if (!file.good())
			return false;
	}
	return rename(temporary.c_str(), path.c_str()) == 0;
}


static bool
WriteTheme(const std::string& name, bool dark, const Color& accent)
{
	std::string directory = ThemesDirectory() + "/" + name;
	for (size_t slash = directory.find('/', 1); ; slash = directory.find('/', slash + 1)) {
		mkdir(directory.substr(0, slash).c_str(), 0755);
		if (slash == std::string::npos)
			break;
	}
	Palette palette = PaletteFor(dark);
	return WriteFile(directory + "/panel.png", Panel(palette).Png())
		&& WriteFile(directory + "/highlight.png", Highlight(accent).Png())
		&& WriteFile(directory + "/prev.png", Arrow(palette.arrow, false).Png())
		&& WriteFile(directory + "/next.png", Arrow(palette.arrow, true).Png())
		&& WriteFile(directory + "/theme.conf", ThemeConf(dark, palette, accent));
}


// The font the candidate window was given, so it is changed again (or given
// back) only while it is still that one.
static std::string
FontFile()
{
	return ThemesDirectory() + "/" + kLight + "/font";
}


static std::string
ReadFirstLine(const std::string& path)
{
	std::ifstream file(path);
	std::string line;
	std::getline(file, line);
	return line;
}


// #pragma mark - CuteFishTheme


CuteFishTheme::CuteFishTheme(fcitx::Instance* instance)
	:
	fInstance(instance)
{
}


void
CuteFishTheme::Update()
{
	fcitx::AddonInstance* ui = fInstance->addonManager().addon("classicui", true);
	if (ui == nullptr || ui->getConfig() == nullptr)
		return;
	fcitx::RawConfig config;
	ui->getConfig()->save(config);
	auto value = [&config](const char* key) {
		const std::string* found = config.valueByPath(key);
		return found != nullptr ? *found : std::string();
	};
	const std::string theme = value("Theme");
	const std::string darkTheme = value("DarkTheme");
	const std::string font = value("Font");
	const bool ours = theme == kLight || theme == kDark;
	// Fcitx5 before 5.1 has one theme, not a light and a dark one.
	const bool hasDark = config.valueByPath("DarkTheme") != nullptr;

	if (!OnCuteFish()) {
		if (!ours)
			return;
		config.setValueByPath("Theme", kDefaultLight);
		if (darkTheme == kDark)
			config.setValueByPath("DarkTheme", kDefaultDark);
		if (font == ReadFirstLine(FontFile()))
			config.setValueByPath("Font", kDefaultFont);
		if (value("TrayTextColor") == kTrayTextLight
			|| (value("PreferTextIcon") == "True" && value("TrayOutlineColor") == "#00000000")) {
			config.setValueByPath("PreferTextIcon", "False");
			config.setValueByPath("TrayTextColor", kTrayTextDefault);
			config.setValueByPath("TrayOutlineColor", "#000000");
		}
		ui->setConfig(config);
		return;
	}
	if (!ours && theme != kDefaultLight)
		return;	// one the user chose

	// What CuteFish says, when its file changed since the last look.
	struct stat info = {};
	stat(CuteFishSettingsPath().c_str(), &info);
	bool unchanged = info.st_mtim.tv_sec == fSettingsTime.tv_sec
		&& info.st_mtim.tv_nsec == fSettingsTime.tv_nsec && !fWritten.empty();
	if (unchanged && ours)
		return;
	fSettingsTime = info.st_mtim;
	CuteFishAppearance appearance = ReadCuteFishAppearance();
	char size[16];
	snprintf(size, sizeof(size), "%g", appearance.fontSize + 2);
	const std::string wantedFont = appearance.font + " " + size;
	const std::string written = std::to_string(appearance.accent) + " " + wantedFont;
	bool rewrote = false;
	if (written != fWritten) {
		Color accent = FromHex(appearance.accent);
		if (!WriteTheme(kLight, false, accent) || !WriteTheme(kDark, true, accent))
			return;
		fWritten = written;
		rewrote = true;
	}

	const std::string wantedTheme = !hasDark && appearance.dark ? kDark : kLight;
	bool changed = rewrote;
	auto set = [&](const char* key, const std::string& wanted) {
		if (value(key) != wanted) {
			config.setValueByPath(key, wanted);
			changed = true;
		}
	};
	set("Theme", wantedTheme);
	if (hasDark) {
		if (darkTheme == kDefaultDark || darkTheme == kDark)
			set("DarkTheme", kDark);
		set("UseDarkTheme", "True");
	}
	// 中 in the menu bar, not the blue app icon, unless the user chose a text
	// icon of their own (then it's theirs, colors included).
	const bool trayOurs = value("PreferTextIcon") != "True"
		|| value("TrayOutlineColor") == "#00000000";
	if (trayOurs && config.valueByPath("PreferTextIcon") != nullptr) {
		set("PreferTextIcon", "True");
		set("TrayTextColor", appearance.dark ? kTrayTextDark : kTrayTextLight);
		set("TrayOutlineColor", "#00000000");
	}
	const std::string fontFile = FontFile();
	if (font == kDefaultFont || font == ReadFirstLine(fontFile)) {
		set("Font", wantedFont);
		if (font != wantedFont)
			WriteFile(fontFile, wantedFont + "\n");
	}
	// Fcitx5 saves it and draws with the new theme.
	if (changed)
		ui->setConfig(config);
}
