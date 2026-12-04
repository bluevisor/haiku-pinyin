// Haiku Pinyin: the settings window, opened from the Deskbar menu. It lives
// in the input_server beside the method and hands each change to the
// method's looper, which applies and saves it at once.
#pragma once

#include <Messenger.h>
#include <String.h>
#include <Window.h>

#include "../engine/Engine.h"
#include "../engine/UIText.h"

class BButton;
class BCheckBox;
class BFilePanel;
class BMenuField;
class BStringView;

enum {
	// To the method's looper.
	kMsgShowSettings	= 'hpSW',
	kMsgApplySettings	= 'hpAS',	// the options, as StoreOptions() puts them
	kMsgEditPhrases		= 'hpPh',
	kMsgShowImport		= 'hpSI',
	kMsgShowExport		= 'hpSE',
	kMsgOpenFolder		= 'hpFo',
	// To the window: the options as the method has them now.
	kMsgSettingsChanged	= 'hpSC',
};

// The language of the menu and the windows, as on the Mac: the system's
// first preferred language (Locale preferences), whatever 简 / 繁 typing is
// set to. Read once.
haikupinyin::UILanguage SystemUILanguage();
// Words in it: the English, the simplified Chinese, or that through
// traditional (the engine's table) for 繁體.
BString UI(const haikupinyin::Converter* traditional, const char* english,
	const char* simplified);

// The options in a message: the settings file's fields.
void StoreOptions(BMessage* message, const haikupinyin::Options& options);
haikupinyin::Options LoadOptions(const BMessage& message);


class SettingsWindow : public BWindow {
public:
								SettingsWindow(BMessenger method,
									const haikupinyin::Options& options,
									const haikupinyin::Converter* traditional);

	virtual						~SettingsWindow();

	virtual	void				MessageReceived(BMessage* message);

private:
			void				_Show(const haikupinyin::Options& options);
			haikupinyin::Options	_Chosen() const;
			void				_Report();
			void				_ShowSync();
			void				_ChooseSync();
			BString				_UI(const char* english,
									const char* simplified) const;

			BMessenger			fMethod;
			const haikupinyin::Converter*	fTraditional;
			haikupinyin::Options	fOptions;
			BMenuField*			fLayout;
			BMenuField*			fVowels;
			BMenuField*			fScript;
			BMenuField*			fPageSize;
			BCheckBox*			fFullwidth;
			BCheckBox*			fEmoji;
			BCheckBox*			fEnglish;
			BCheckBox*			fCloud;
			BCheckBox*			fFuzzy[3];
			BStringView*		fSyncFolder;
			BButton*			fSyncOff;
			BFilePanel*			fSyncPanel;
};
