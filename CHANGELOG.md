# Changelog

What changed for people using 海酷拼音, newest first. Add to **Unreleased**
as changes merge; at release, `tools/release-notes.sh` turns that section
into the GitHub release notes and the Mac updater's feed, and it's renamed
to the version.

## 0.1.57 — 2026-12-24

- **No more crash when the AI answers late (Mac).** If you committed or
  dropped a word just before the AI chose among its candidates, the input
  method could crash, and apps already open could stop taking Chinese until
  you reopened them. A late answer is now ignored.

## 0.1.55 — 2026-12-09

- **At home on CuteFish.** With Fcitx5 on the CuteFish desktop, the
  candidate window now looks like CuteFish's own popups: rounded, with a
  soft shadow, white or dark grey as the system is set (and switching with
  it), the chosen candidate in CuteFish's accent color, in its UI font. The
  settings window takes CuteFish's look too: its greys, the accent on
  switches, the window buttons as colored dots on the left. The 中/英 menu
  item names Shift as ⇧, as CuteFish's menus name keys. Other desktops
  look as before; a candidate window theme you picked yourself is kept.
  The menu bar shows 中 for the input method, in the bar's own white or
  black, in place of the blue app icon.
- **One settings item in the Fcitx5 menu.** The menu had both 设置… and
  Fcitx5's own Configure, which open the same window; 设置… is gone.

## 0.1.51 — 2026-12-03

- **Menus and settings in your system's language, on Linux and Haiku
  too.** As on the Mac: English unless the system is in Chinese; then
  简体, or 繁體 for Chinese as written in Taiwan, Hong Kong and Macau. The
  input method's menu, its settings window, the 词库 dialogs and its
  messages all follow it. Until now Linux's menus and Haiku's menu and
  settings window were always in simplified Chinese.
- **The full menu with Fcitx5.** On Fcitx5 desktops (CuteFish, KDE and
  others) the input method's menu had only 中/英 and 词库. It now has
  everything the GNOME (IBus) menu has: 全拼 or a 双拼 layout, how 双拼
  spells a o e, 简体/繁體, the options (全角标点, Emoji, 中英混输, 云候选,
  模糊音), candidates per page, and 设置…, which opens 海酷拼音's own page
  of Fcitx5's settings. A choice takes effect at once and is saved.
- **English words the list lacks, as typed in shuangpin.** Keys that only
  glue into characters that mean nothing together (落囊体么 for longtime)
  now offer the letters as typed first, then the characters to pick one by
  one, as keys no syllable explains already did.

## 0.1.46 — 2026-11-25

- **Contractions come out as English.** what's, don't, it's, I'm, you're
  and the like are offered first as typed, instead of turning into
  what色: the ' used to be read only as the mark that splits syllables.
  In full pinyin it still splits them (xi'an is 西安). Shuangpin pairs
  keys and needs no such mark, so there a ' always means English, and
  Return keeps it.

## 0.1.44 — 2026-11-17

- **English as soon as it can't be shuangpin.** In shuangpin, once two
  keys pair into no syllable, the page turns English: ex offers exam,
  exit and more, and shuangpin comes out as shuangpin instead of
  sh差囊睥睨. Full pinyin mixed into shuangpin (混拼) isn't an option, so
  one such pair is enough. Whenever English comes first, the reading that
  glues words around stray letters (sh差囊睥睨, 饿x啊门派) is gone.
- **No more nonsense glued into one candidate.** Characters stuck to words
  they never go with (差囊睥睨 for chanangpini) aren't offered as if they
  were a word: 刹那 and the single characters come first, to pick one by
  one. Sentences that read (我想吃饭, 请问有发票吗) still come whole.

## 0.1.42 — 2026-11-17

- **Emoji for English and everyday words.** ok now offers 👌 (the list
  only had OK, and case had to match), and common English words get one
  too: hello 👋, thanks 🙏, lol 😂, fire 🔥, good 👍, coffee ☕. So do
  greetings the list lacked: 生日快乐 🎂, 晚安 🌙, 早安 🌞, 对不起 🙏,
  圣诞 🎄, 哈哈哈 😂.
- **English over longer nonsense.** An English word now comes first
  however many syllables its keys happen to glue into: update, not 抽打特,
  in shuangpin; delete, server, module, config, database; banana, not
  办案啊, in full pinyin. A short phrase that reads still stays first
  (地址的, 错的).

## 0.1.39 — 2026-11-14

- **English where it makes more sense.** An English word you type comes
  first when the pinyin only fits by guessing at a syllable (mac is Mac,
  not 马车, which is mache, or 马刺 in shuangpin; cmd, not 聪明的; http, not
  合同谈判), when whole syllables only glue into nonsense (time, not 提么 in
  shuangpin), or when it's no pinyin at all (git, not gi他; cmd in
  shuangpin, not cm的). Right after English or a symbol joining it
  (cmd+shift, file.txt) English wins too. So `cmd+` and `mac.` stay as
  typed whichever key ends the word. Pinyin keeps its place where it
  reads: 我们 for women, 错的 in shuangpin, 射 for she, 我们 for wm, 你好
  with a slip after it, 3行 after a digit. `.` and `:` stay ASCII after an
  English word (http:, mac.app), and the word list gained everyday
  computer words it lacked (git, JSON, npm, GitHub, iPhone).
- **Sync between machines.** Pick a folder your own sync tool already keeps
  alike (iCloud Drive, Dropbox, Syncthing, Nextcloud, a network share) under
  同步 in the settings window, on Mac, Linux and Haiku, and the words it
  learned, the ones you forgot with Ctrl+Delete, and your custom phrases
  follow you between machines. There's no server: each machine writes only
  its own file there, so the sync tool makes no conflict copies, and the
  same word learned on two machines isn't counted twice. The folder holds
  your learned words, so pick one only you can read. `hpcli sync FOLDER`
  does one round by hand.
- **Better sentences.** Whole sentences come out right more often (88% of
  the conversion benchmark, from 85%; 85% of a second set written apart
  from it, from 77%): word pairs now reach into the dictionary's longer
  phrases (去看电影, 我想), 吧 and 吗 end sentences where 把 and 码 don't
  (看电影吧, 便宜一点吗), and a finished syllable at the end is read as typed
  (休息, not 修行). When the sentence isn't right, the next best one or two
  follow it on the page (收银台在那里, then 收银台在哪里).
- **Abbreviations**: z, c or s before an h that's an initial too reads as two
  initials, so `zhrmghg` gives 中华人民共和国 and `shzy` 社会主义.
- **Mac: Report a Problem…** in the settings gathers the diagnostics and a
  summary of any crash reports from the last 30 days, shows it all for you to
  edit, and opens a filled-in GitHub issue in your browser. Nothing is sent
  unless you submit it there. After a crash, the settings window offers this
  at the top.
- **Mac: Uninstall…** at the bottom of the settings window removes 海酷拼音.
  It switches you to your English keyboard layout first, takes it off the
  input menu and deletes the app once it has quit. Your learned words, custom
  phrases, AI models and settings stay, unless you tick the box to delete
  them too.
- **Linux: a settings window.** Every setting in the top-bar menu, the 词库
  actions, and **Report a problem**, which opens a new GitHub issue with the
  version, the system and the settings filled in (never anything you typed).
  It opens from 设置… in the IBus menu, the gear by the input source in GNOME
  Settings, and `ibus-setup`; changes take effect at once, with no restart.
  It works with Fcitx5 too, beside Fcitx5's own configuration tool. Chinese,
  or English when the system's language isn't Chinese.
- **Linux packages**: the apt release key moved to
  `/etc/apt/keyrings/haiku-pinyin-archive-keyring.gpg`, a conffile like the
  apt source beside it. `apt remove haiku-pinyin-data` used to delete the
  key but keep the source, so every `apt update` after it warned
  `NO_PUBKEY`; now remove keeps both, working, and `apt purge` takes both.
- **Haiku: a settings window.** 设置… in the Deskbar menu opens it: the
  menu's settings in Haiku's own boxes, the 词库 actions, and Report a
  problem (the same prefilled GitHub issue). Changes take effect at once,
  and the window follows changes made in the menu.
- **Linux: Fcitx5.** 海酷拼音 also comes as a Fcitx5 addon now (KDE Plasma,
  and wherever Fcitx5 runs), doing all the IBus engine does: inline
  composition, the candidate window, Shift for 中/英, 云候选, the words it
  learns, and every setting, in Fcitx5's configuration tool. Both keep their
  settings and learned words in `~/.config/haiku-pinyin/`, so switching
  frameworks keeps them.
- **Linux packages**: three .debs now, `haiku-pinyin` (IBus),
  `fcitx5-haiku-pinyin` (Fcitx5) and `haiku-pinyin-data`, which both need and
  which now adds the apt repository; `apt upgrade` brings it in. For Arch, a
  PKGBUILD ready for the AUR, and for Fedora a spec, build
  `ibus-haiku-pinyin`, `fcitx5-haiku-pinyin` and `haiku-pinyin-data`.
- **Linux**: 云候选 keeps up with fast typing. An answer that came back after
  you'd typed on was dropped, and what you'd typed since was never asked.
- **Custom phrases (自定义短语)**, on macOS, Linux (IBus and Fcitx5) and
  Haiku: `phrases.txt` next to the learned words maps a code to text
  (`dz,1=` your address), at the place among the candidates you choose,
  several per code, in full pinyin and shuangpin alike. Sogou's `PhraseEdit.txt` and Rime's
  `custom_phrase.txt` work as they are. It's read again when you save it.
- **Import and export words**: 导出 writes what it learned as text; 导入
  reads that back, Rime's user dictionaries, Sogou's exported words and
  custom phrases, and the Mac's text replacements, merging with what's
  there. In the Mac's settings, the 词库 menu on Linux (the top bar with
  IBus, the tray with Fcitx5), the Deskbar menu on Haiku, and
  `hpcli import` / `hpcli export`.
- **Haiku**: the shuangpin a o e choices in the Deskbar menu now take effect.
- **macOS**: the settings window, the 中/英 bubble, model downloads and
  update messages follow the system's language, as the input menu does:
  English, 简体 or 繁體.
- **macOS**: on an Apple silicon Mac with no AI model, a small card offers
  the on-device AI once, after you've typed a word and paused. It never takes
  the keyboard, goes at the next key, and Set Up… opens the settings at the
  download.
- **macOS**: **Diagnostics → Copy** in the settings copies what a bug report
  needs (version, Mac, settings, AI and update state, the AI's log), never
  what you type or the words it learned.
- **macOS**: VoiceOver reads the highlighted candidate and its place on the
  page as it changes, and can pick any candidate.
- **macOS**: a chosen AI model that's been deleted now shows the AI off, with
  a note saying so; it showed on while nothing ran.
- **云候选 is off until you turn it on**, on macOS, Linux and Haiku. Cloud
  candidates send the pinyin you're composing to Google Input Tools, so a new
  install no longer does that before you agree. (On the Mac, 0.1.17's
  settings showed it on while the input method had it off.)
- **macOS**: when the AI can't run (no model downloaded, the chosen model
  missing, or a model that fails to load), AI 选词 and AI 补全 show off, and
  the settings say why. A broken model is no longer reloaded every 30 seconds
  while you type.

## 0.1.17 — 2026-11-10

- **云候选 on by default** (cloud candidates from Google Input Tools, marked
  ☁), on macOS, Linux and Haiku. Only the pinyin you're composing is sent,
  never text you've committed. Settings you already saved keep their value.

## 0.1.16 — 2026-11-10

Signed installers on every platform.

- **macOS**: a `.pkg`, signed with a Developer ID Installer certificate and
  notarized. It installs for you alone into `~/Library/Input Methods` (no
  admin password), switches to it, and takes over from an older copy.
- **Linux**: the `.deb` adds the project's apt repository and release key, so
  `sudo apt upgrade` brings new versions, and apt refuses any that aren't
  signed with the key.
- **All**: `SHA256SUMS`, signed with the release key in `SHA256SUMS.asc`.

## 0.1.13 — 2026-11-09

- **macOS**: 简体 / 繁體 right in the input menu; the input menu follows the
  system language (English, 简体 or 繁體); the settings subtitle mentions the
  on-device AI.

## 0.1.10 — 2026-11-08

- **macOS**: the settings window has a solid title bar; scrolled settings no
  longer show through behind it.

## 0.1.9 — 2026-11-08

First release for all three platforms: macOS (signed, notarized disk image),
Linux (IBus `.deb` for arm64 and amd64) and Haiku.

- **v-mode** everywhere: `v123` → 壹佰贰拾叁, sums, dates, symbols.
- **macOS**: on-device AI picks and gray completion (Tab), and in-app model
  download.

## 0.1.8 — 2026-11-08

- **macOS**: gray AI completion after the cursor (Tab to accept), automatic
  updates, in-app model download.
- v-mode for numbers in 大写, dates and symbols.

## 0.1.1 — 2026-10-26

- **联想 completes phrases**: after 祝你生日 the first suggestion is 快乐, then
  礼物, 蛋糕.
- **Cleaner 联想**: no more particle-bound fragments (的人, 他的, 你啊) or rare
  oddities.
- **Candidate window**: its left border no longer goes missing after it
  resizes.

## 0.1.0 — 2026-10-26

The first release, for Haiku.

- Full pinyin and shuangpin: 拼音加加, 小鹤, 自然码, 微软, 智能ABC
- Whole sentences, scored with word pairs and the word typed before
- Abbreviations and half-typed syllables: `zgr` → 中国人, `bjdx` → 北京大学
- 联想, 模糊音, 中英混输, emoji, 简体 / 繁體, full-width punctuation
- Learns the words you pick; Ctrl+Delete forgets one
- Optional cloud candidates (Google Input Tools), off by default
