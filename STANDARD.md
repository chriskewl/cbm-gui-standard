# Chris Kewl CBM Text-Based GUI Standard

**Version 1.23**, January 1, 2027, by [Chris Kewl](https://chriskewl.com)

## Purpose and scope

Every Chris Kewl text-screen program should look, read and behave the same, so a user who knows one knows them all. GUI Demo is the reference: a real C64 program that shows every part of this standard. The rules grew out of SIDAmp, which moves to them like every other program.

- **Covers:** Chris Kewl programs for Commodore (CBM) 8-bit machines: the C64 family (C64, C64C, SX-64, C64 Ultimate, Ultimate 64), the C128, and others (VIC-20, PET, Plus/4) if a program targets them. Today that’s SIDAmp, StrikeTerm Ultimate, C64U 2600 and UltiPix.
- **The screen is 40 x 25.** Every program in this standard is built for the 40-column, 25-row text screen. 80-column (C128, PET) and 22-column (VIC-20) screens aren’t covered yet, but could be adapted to it: the same bands, layouts, colors and keys, with the columns stretched or squeezed.
- **Doesn’t cover:** Android and Windows apps (SIDAmp for Android and Desktop), websites, or Twitch overlays. Their look can borrow from this, but they follow their own platform’s rules.
- **How to use it:** a new program starts from these rules. An existing one moves toward them at its next release, not all at once.
- **Words in this doc:** *must* is required; *should* is the default unless there’s a reason; *may* is optional.

## Screen layout

Every main screen uses the same bands, so the eye always knows where to look. The body’s layout follows what the screen shows: each kind of content has one layout, used the same way in every program.

```text
               SIDAmp v1.0 R1                  <- row 0   top line
+---------- Playlist: /Folder ---------+       <- row 1   title bar
  UP         After All    Against All   #      <- rows 2-19  body (18 rows)
 Big Love     Brilliant    Broken Wings  A
 ...
                                               <- row 20  blank
 After All                              2:00   <- row 21  hint line
+-- Mono ------------------ Page 1/8 --+       <- row 22  status bar
 F1 Play   F3 Random F5 Config F7 Help        <- row 23  key bar
 F2 Disk   F4 Favs   F6 About  F8 Quit        <- row 24  key bar
```

| Rows | Band | What goes there |
| --- | --- | --- |
| 0 | Top Line | The program’s name and version, centered, and nothing else. Never changes between screens. The setting CPU and REU, in Look and off by default, adds the CPU speed on the left and the REU size on the right. A program may use the two ends for something people need all the time there, like a clock. |
| 1 | Title bar | The screen’s name in reverse, centered, with its context after a colon (Playlist: /Folder). |
| 2-19 | Body | The screen’s content: a list, a form, a page of text. A long list may use column 39 for a scroll bar or an A-Z index. |
| 20 | Blank | Always empty, so the content never touches what’s under it. |
| 21 | Hint line | A hint, or the highlighted item’s details. |
| 22 | Status Bar | A line with labels set into it: the current state (Mono, Folder), a position on the right (Page 1/8, Song 3/20). Short messages appear here too. |
| 23-24 | Key bar | The eight function keys, two rows of four: odd keys on row 23, even keys under them on row 24. Each key cap is reversed; its label follows in plain text. |

Those row numbers are for a screen with two rows of keys (see The bottom of the screen).

- The border and background are black on every screen.
- A screen that needs the whole display (a picture, a screensaver, a title card) may hide the bands, and must bring them back exactly as they were.
- Full-screen text pages (Help, About) keep rows 0, 1 and 22-24 and use the body for the page.
- **A blank row goes under every heading:** a page’s or a group’s name, then a blank row, then what belongs to it.

### The bottom of the screen

The bottom is built from the last row up, always in this order, however many rows of keys a screen has:

```text
 content
 (blank row)
 hint line
 status bar
 key rows, as many as the screen needs, the last one on row 24
```

- **The key rows touch the bottom.** A screen with one row of keys has it on row 24, its status bar on row 23 and its hint line on row 22. With two rows of keys they are 23-24, 22 and 21. A screen with more key rows moves everything up the same way. Taking key rows away never changes the order.
- **No hint line** (Help, About): the blank row is right above the status bar.
- **A hint that needs two lines** grows upward, and the blank row stays above it.

### Hint line

The line right above the status bar, on screens and with dialog boxes. What goes on it is up to each program: a hint, the highlighted item’s name and details, a status. A screen may leave it out. How it looks is always the same:

| What it says | Color |
| --- | --- |
| The name of the highlighted item | Light gray (15) |
| A fact about it (a song’s time, a file’s size) | Mid gray (12) |
| A hint or a tip | Mid gray (12) |

- **The words stay in columns 2 to 37.** A hint is centered. A name with a fact has the name starting in column 2 and the fact ending in column 37, always at the two ends. A name alone, when its fact isn’t known, goes where a hint goes.
- **At most one fact.** A name too long for its room is cut with …, with a space before the fact.
- **Two settings,** in Config with the other look settings. **Hint Position:** Centered (the default) or Left, which starts hints in column 2. **Hint Style:** Plain (the default) or Inverted.
- **Inverted is the same colors, flipped:** black words on a strip from column 1 to 38, just inside the corners of the box. The strip is mid gray for a hint. For a name with a fact it is light gray, turning mid gray one column before the fact. The … flips with the rest. The words are in the same columns in both styles, so nothing moves when the setting changes.
- **In a list** the scroll bar stops at the last row of names, on the screen or in the border, so it is exactly as tall as the list. An A-Z index on the screen stops there too; letters in the border may use the whole height.

### Body layouts by content

Pick the layout from what’s on the screen, not from the program. SIDAmp’s screen is the model for each.

| Content | Layout | Model in SIDAmp | How it works |
| --- | --- | --- | --- |
| Items to pick from (files, songs, folders, entries) | **Pick list** | Playlist | Names in 3 columns of 12 characters, or 2 columns (18 and 19) when names run long; the program picks, or offers it as a Config setting (List Columns). Names are colored by kind (item, place to go into, the way back). A reversed cursor bar marks the selection. Optional index down column 39 (A-Z). Pages with + / -, find by typing, the position on the status bar (Page 1/8). |
| Settings to change | **Options** | Config | Settings in groups: each group’s heading in white, its settings indented under it, values in one column. The selected setting’s name turns white and its value gets the cyan bar (see Settings rows). The hint line explains it; the status bar names its group and counts them (Look, Group 4/8). All the groups are one long list that scrolls, with a scroll bar in column 39, never separate pages. Model: StrikeTerm Ultimate’s Config. |
| Text to read (help, about, credits, info) | **Pages** | Help, About | A heading, then lines of text or key-and-meaning pairs. + and - or cursor left and right turn the page, with both keys on the key bar; the page number is on the status bar (Page 1/4). |
| Something happening now (playing, loading, connected) | **Live view** | Now Playing | The thing itself up top (title, author, details), then its progress (time, a bar), then what’s before and after it. Updates in place without redrawing the screen. |
| A question or a problem | **Message box** | The quit and error boxes | A dialog box in the middle of the screen; the rest of the screen dims until it closes. See Dialog boxes. |

A new kind of content gets a new layout only when none of these fits, and then it joins this table.

**Scroll bars.** Any body list longer than the screen shows a scroll bar. A full-width list (3 or 2 columns, like SIDAmp’s playlist) puts it in column 39, with the last column of names running right up to it; a picker puts it in column 38, leaving one empty column at the right edge to match the left. The bar’s thumb is sized to the share of the list on screen (20 of 60 lines = a third of the bar), and its position matches where that part sits in the list. Top of the list = thumb at the top; end of the list = thumb at the bottom. The bar is exactly as tall as the list: it starts at the first row of names and stops at the last, never running down beside the hint line. A bar in the border follows the same rule, with its thumb the same size and in the same place as the one on the screen. It never shows when everything fits. A dialog box list longer than its space scrolls the same way, with the bar inside the box’s right edge.

**Scroll bar, A-Z index or nothing:** a long list’s edge column shows one of three things, and each program chooses (it may offer the choice as a Config setting, e.g. List Edge: Scroll Bar / A-Z Index / None): a **scroll bar** (where you are in the list), an **A-Z letter index** (SIDAmp’s playlist: the letters you can jump to), or **nothing**, a clean edge where paging with + / − and the page count in the status bar are all there is. Never two in the same column. On a machine with a turbo of 40 MHz or more there is a fourth choice, In Border: the scroll bar in the right border and the A-Z letters in the left one, the letters on this page in light blue and the rest in dark gray. Border Letters (Left / Right) can put them on the right, behind the scroll bar. Border Gap (None / Half / Full) sets the space between the names and both bars, always the same on both sides: 3, 7 or 11 pixels, half a column a step, with Half as the default. The one setting covers everything a program draws in any border: left, right, top and bottom. Where the chosen gap doesn’t fit, the bar uses the largest gap that does, because the whole bar has to stay visible. Border bars never move or replace anything on the screen itself: all 25 rows stay where they are. The one exception is bars on the first and last rows, which a full-picture screen (a terminal) shows and hides with CTRL+F1. Those cover the two rows on purpose, Border Gap doesn’t apply to them, and hiding them brings the rows back as they would be without the bars, with anything that arrived in the meantime. Both settings are gray unless List Edge is In Border. The names get the edge column too (3 columns of 12, 12 and 13, or 2 of 19). It’s only offered where it can run, it’s never the default (old TVs hide the border), and the bars dim behind a dialog box and hide for the screensaver. Whatever the choice, **typing letters searches**: the list jumps to the first match as you type, with the typed text shown in the status bar, and + / − always page.

**Where the choice applies:** only on a program’s main content screens (SIDAmp’s playlist, a file browser, a BBS list). Dialog box lists, pickers and settings screens always show a scroll bar when they don’t fit; they never use the A-Z index or None, so every form and dialog box behaves the same in every program.

**List padding:** a full-width list keeps one empty column on each side (column 0 and column 39), like SIDAmp’s playlist. When the list is long enough to need a scroll bar (or uses the A-Z index), that right-hand padding column is where it goes; a list that fits keeps column 39 empty.

**List order:** lists are always in ABC order. Folders come first, in ABC order too, and the names after them start on a new row, so a list never looks out of order. The exception is a list people put in order themselves, such as a playlist or a slideshow: it keeps its own order and has no letters.

**Letters on the left side:** in a program with sides (see Bars and status messages), a main list in ABC order with 2 or more pages has letters in column 0, in place of the left side line. The scroll bar shows on the right at the same time. A list that fits on one page has the plain side line.

- **Page 1 shows # to S.** # is for names that start with a number. Later pages move on through the alphabet, only as far as the last letter they need, and stop at Z.
- **White** means a name on this page starts with that letter. **Dark gray** means none does.
- **Names past S:** when a page has names whose letters don’t fit, letters no name on that page uses drop out to make room, the lowest ones on the screen first.
- **Still no room:** the page ends before the first name whose letter doesn’t fit, and the rest go on the next page. Pages can then hold different numbers of names, so the page count, + and − and the scroll bar go by where each page really starts.

### Text entry

Two controls: a **text field** for one line and a **text box** for several. Both use the same editing keys; they differ only in how you finish.

**A text field’s three states:**

1. **At rest:** plain light gray text, no frame: a value like any other.
2. **Selected:** white label, the value in the cyan bar (“you’re on this”, not typing yet).
3. **Editing (once you type or press RETURN):** the bar goes away and the field becomes an input line: the text in **white**, a **mid gray underline** across the full field width (the room there is), and a **white block cursor** where you type, with the editing keys on the key bar. White means an active, working state; cyan keeps meaning selected. Cyan is never the typing cursor.

**The cursor blinks** like the C64’s own: on and off every 20 jiffies (a third of a second), the speed everyone knows from the READY prompt, and clearly faster than the pause icon’s 1-second blink. Each key press shows it solid and restarts the blink, so it never vanishes while you type.

**Text longer than the field:** at rest it is cut with `…` (selected or not). While editing it scrolls instead: cursor left and right move through the text (to fix a typo in the middle, like an extra t), and a yellow **←** at the left edge / **→** at the right edge shows text hidden on that side; both show when text is hidden on both sides. The arrows take the place of a character, so the field never grows; the `…` and the arrows never show together. The cursor shows the letter it sits on reversed. When editing ends, the field shows the **start** of the text again.

**Text field (one line)** — names, addresses, ports, file names, search.

- No frame. At rest: plain light gray text. While editing: white text on a mid gray underline (the C64’s bottom-line character) that shows the room left.
- Text longer than the field scrolls sideways; a yellow ← or → at the edge means more is hidden that way.
- In Config, highlight the setting and just type to start editing (RETURN works too; + and - keep jumping by group); the hint line gives the limit (Just type. Up to 40 characters.). In a search box, typing starts editing straight away.
- RETURN or F1 finishes and keeps the change. ← or RUN/STOP cancels: the old text comes back.

**Text box (several lines)** — messages, notes, descriptions.

- Framed, with its name in the top edge and a counter in the bottom edge (133/255). At rest: dark gray frame, light gray text; editing: both brighten.
- Words wrap by themselves. Text taller than the box scrolls; a yellow ↑ or ↓ on the right edge means more is hidden.
- Highlight it and press RETURN to start editing. RETURN then adds a new line, so F1 finishes and keeps the change.
- ← or RUN/STOP cancels. If anything changed, it asks first: a Confirm, Throw away your changes?, with Discard / Keep Editing, the highlight on Keep Editing. If nothing changed it just leaves.

**Both**

- The cursor is a blinking white block (white = being worked on). Typing is mixed case the C64 way: plain keys lowercase, SHIFT capitals.
- Editing keys: cursor left/right move in the text, up/down move between lines in a text box, HOME jumps to the start, CLR (SHIFT+HOME) clears everything, DEL erases to the left, INST (SHIFT+DEL) opens a space.
- Each field or box can limit what it accepts (numbers only, file-name characters, anything). A refused key types nothing and shows a Warn on the status bar (Numbers Only, Field Full), with the Warn sound if sounds are on.
- **Task keys.** While editing, the status bar shows a yellow Alert item naming the task (Editing: Address), and one row of editing keys takes the place of the screen’s F-keys, with **yellow** caps, always in the same columns: **F1 Done** (column 1), **F3 Undo** (column 11), **F5 Show** (column 21, password fields only) and **← Cancel** (column 31). The other editing keys (DEL, CLR, HOME, INST) work without being shown, and Help lists them on its own page, Typing in a Field. Cyan caps always mean the screen’s own keys; yellow caps mean keys for the task you’re in. Any future task with its own keys uses yellow too.
- **F3 Undo** puts back the text from before the last Clear, or else from before editing started. Pressed again, it brings the newer text back, so it is a redo too. The first change after an undo starts a new undo point. It is gray while there’s nothing to undo.

**Input dialog box** — a fifth dialog box kind, for a short question that needs typed text (Save Playlist). The question, a blank row, one text field 30 wide, a blank row, then buttons such as Save / Cancel. Typing starts straight away; RETURN presses the highlighted button; ← and RUN/STOP cancel. Like every dialog box, the rest of the screen dims.

**Range checking.** A number field takes digits only and has a range (Port: 1 to 65535), given on the hint line. It refuses more digits than the largest value has, and a value outside the range is refused when you leave the field: the label turns light red, a Warn message says what’s allowed (“Port Must Be 1 to 65535”), and the cursor stays in the field.

**Password fields.** Typed characters show as `*`. F5 Show on the editing key bar shows the real text until it’s pressed again; leaving the field hides it again.

**Forms in a dialog box.** A dialog box can hold several fields (Add BBS: Name, Host, Port, User, Password), laid out like a Config screen: labels in a column on the left, fields to the right, the active label highlighted. Cursor up/down move between fields, RETURN moves to the next field, and the buttons sit at the bottom with descriptive words (Save BBS / Cancel). F1 Done saves from any field; ← or RUN/STOP cancels and, if anything was typed, asks Discard / Keep Editing. Save only goes through when every field is valid; otherwise the first bad field is highlighted with its Warn message. Up to 34 wide like any dialog box, or full screen for a big form.

### Numbers and levels

Settings that take a number show the number itself. No slider bars: the standard keeps to plain text.

- **A short list of values** (Screensaver: Off, 1, 2, 5, 10 Min): cycle with left/right. Shown as `< 2 Min >`, with the < > always there.
- **A level** (Volume, brightness, speed): always shown as **1 to 10**, whatever the hardware uses underneath (the program maps 1–10 onto the SID’s 0–15). Cycles the same way, `< 7 >`; holding left or right repeats. A level that can be switched off starts with the word **Off**, never 0: `Off, 1, 2 … 10`. Only offer Off where it means something: a music player’s own Volume has no Off (Stop and Pause cover silence).
- **Many values in steps** (Song Time 0:30 to 10:00): cycles in steps, `< 3:00 >`.
- **Any number** (a port, 1 to 65535): a numbers-only text field (see Text entry); typing or RETURN edits it.
- In every case the hint line gives the range or the steps (“Left and right: 1 to 10.”). Real quantities keep their own units and numbers (minutes, a port, a color).

### Bars and status messages

The title bar (row 1) and the status bar (row 22) are drawn the SIDAmp way, by one bar routine that every program shares.

- **Always whole.** Every change redraws the entire row: the line, its glow and every label. Nothing else ever writes to a bar row, so a bar is never left half-drawn or with old colors.
- **The line.** It runs the full width of the screen and ends in a square corner on each side, in columns 0 and 39. The title bar’s corners turn down (screen codes $70 and $6E), the status bar’s turn up ($6D and $7D), so the two bars box the screen in. All four corners are always dark gray (11), even on the status bar, where the line right next to them can be lighter. The rest of the line glows around each label: light gray (15) for the 2 characters next to it, mid gray (12) for the next 2, dark gray (11) everywhere else.
- **Sides are optional.** A program may close the box with a line down both sides (`$5D`, dark gray), from the title bar to the status bar. It isn’t a requirement. The sides take columns 0 and 39, and the content gets columns 1 to 38. A scroll bar stays in column 39 and is part of the right side: its rows show the scroll bar, every other row shows the side line. Hearts move to column 1. On a long list in ABC order, the letters are the left side (see Letters on the left side). A program that has sides should have them on every main screen.
- **Items.** A bar shows up to 3 items, each reversed, in Title Case, with a space on each side. One item is centered; two go left (from column 3) and right (ending at column 37). With three, the middle one sits halfway between its neighbors, not in the middle of the screen, so the gaps match, with at least 2 columns on each side of it. The title bar always holds exactly one item, a Title, so the screen’s name is always centered in the same place; state, position and messages belong on the status bar, and machine facts in System Properties. The routine can draw up to 3 items on either bar, so a screen that truly needs more up top can be made an exception later.
- **Roles.** Each item has a role, and the role sets its color:

| Role | Color | For | Example |
| --- | --- | --- | --- |
| Title | White (1) | the screen’s name | Playlist, Config |
| Info | Light blue (14) | state and position | Stereo, Page 1/2, Song 3/18 |
| Alert | Yellow (7) | something happening or waiting | Saving: Settings, Loading, Autoplay In 27 |
| Warn | Light red (10) | a problem | Unsaved Changes, Nothing Found |
| Done | Light green (13) | something finished or succeeded | Saved: Settings, Downloaded: Lyrics.txt |

- **Too wide.** When the items don’t fit with a gap between them, the least important drops until they do. Most important first: Alert, Warn, Done, Title, Info.
- **Messages.** A status message is just an item in the status bar’s left (or only) slot. Alert stays while the work runs. Warn and Done clear after 3 seconds or on the next key, whichever comes first, and the bar goes back to its normal items.
- **Wording.** When a message names a thing, the action comes first, then a colon, then the thing: Saving: Settings, Saved: Settings, Playing: After All, Picked: Yellow, Added: Level 29. A message that is complete by itself takes no colon: Discarded Changes, Swapped Two Keys, Reset All Keys. A Warn just says what’s wrong: Nothing Found, Drive 9 Not Answering.
- **Saving.** Show Alert while saving (Saving: Settings), then Done (Saved: Settings, or where the copies went: Saved: Flash and Disk), or Warn with the reason if it failed with nothing to decide (Can’t Save: Write Protected). A failure that needs a choice gets an Error dialog box.
- **One at a time.** A new message replaces the old one; messages never stack or scroll.

### Dialog boxes

A dialog box asks a question, reports a problem or shows a wait. There are five kinds, and only five (the fifth, Input, is under Text entry):

| Kind | For | Frame color | Buttons |
| --- | --- | --- | --- |
| Confirm | quitting, deleting, overwriting, leaving unsaved changes | White (1) | the action and a safe way out: Quit / Stay; Save / Quit / Stay |
| Error | something went wrong | Light red (10) | OK, plus a button that fixes it when there is one (Pick Drive) |
| Working | a wait that normally takes 2 seconds or more, or could take any time | Yellow (7) | Cancel; the box closes itself when the work is done |
| Choice | picking one of a few options | White (1) | the options as a list, then Cancel |

**Look**

- A line frame in ck.fnt’s box characters, in the kind’s color, with the title reversed and centered in the top edge.
- Inside, top to bottom: a blank row, one line of what happened (white), one line of what to do (light gray), a blank row, the buttons, a blank row. A Working box puts its progress bar in place of the second line.
- Buttons are descriptive words in Title Case that say what happens (Remove / Keep, Save / Discard / Cancel), with the safe button last. Two or three buttons share one row in equal columns: 2 columns of 15, or 3 columns of 10, filling the 30 usable columns exactly. Each word is centered in its column with at least one space on each side, so a word is at most 13 characters (2 buttons) or 8 (3 buttons). Four or more choices are a Choice list, not buttons: one per row, with round or square marks (see Pick one or pick several). The box opens with the highlight on the current choice. Under the list, after a blank row, OK and Cancel are real buttons (2-button row); moving down past the last choice reaches them. OK applies the marked choice; Cancel, ← and RUN/STOP leave the setting as it was. The dialog box routine picks the layout itself: if any word is too long for its column (more than 13 characters with 2 buttons, more than 8 with 3), the dialog box becomes a Choice list instead, with the last (safe) button as the button under it, so a word is never cut. Every button is a reversed bar, like the F-key caps, with one space of black on each side of it (bars 13 wide for 2 buttons, 8 wide for 3). Unselected buttons are reversed light gray (15); the selected one is reversed cyan (3), the same as the list cursor.
- Always 34 columns wide, at columns 3-36 (centered), leaving 30 usable columns inside the frame and a space on each side. Height fits the content, kept between the title bar and the hint line. Text lines are at most 30 characters; longer text wraps at a word and the box grows to fit.
- While a dialog box is open, everything else on the screen dims to dark gray: top line, title bar, body, status bar and key bar. The program saves the screen’s colors (1,000 bytes; in the REU when there is one) and puts them back exactly when the box closes. Live updates behind the box (a clock, a progress bar) pause or draw in dark gray.

**Use**

- Cursor or joystick only: left/right (up/down in a Choice list) moves the highlight; RETURN or fire presses the highlighted button. No letter shortcuts.
- The highlight always starts on the safe button: Stay, OK, Cancel. Doing something destructive takes a deliberate move and a press.
- ← and RUN/STOP back out, the same as Cancel or Stay. They never confirm anything.
- F-keys do nothing while a dialog box is open; that is why the key bar dims. The one exception is a box with text fields: while you edit, the key bar lights up with the editing keys (F1 Done, F3 Undo, F5 Show, ← Cancel).
- One dialog box at a time; they never stack. When one leads to another (an error during a Working box, a question while testing the joystick), the frame stays where it is, its size and position unchanged, and only the inside is cleared and redrawn with the new title, text and buttons. Going back redraws the inside again.

**Pick one or pick several**

- **Pick one (radio):** every choice has round brackets, `( )`; the current choice has the ball in green, `(●)`. Moving the cursor doesn’t move the ball; RETURN or fire on a choice moves it there and the highlight jumps to OK, so a second press keeps it. OK applies it, Cancel keeps the old one. Hint line: “RETURN Picks One.”
- **Pick several (checkboxes):** every item has square brackets, `[ ]`; each checked item has a green check, `[✓]`. RETURN or fire checks or unchecks the item under the cursor. OK applies them all, Cancel keeps things as they were. Hint line: “RETURN Checks or Unchecks.”
- The bracket shape says which kind of list it is, even before anything is picked: round = one, square = several. Both use the same Choice dialog box, keys and OK / Cancel buttons.
- On the highlighted row only the mark is reversed (black on cyan) and the item’s name turns white.

**Where the marks go (the rule):** a mark that is part of a **list** goes on the **left**, right before the item name (`( ) Loop 1`, `[✓] Folders`), so the eye never travels across the row. A mark that is a **single control** (one setting with its own label, like `Autostart   [✓]`) goes on the **right**, in the value column. Same characters and colors either way.

**Highlighting a mark:** on the selected row only the mark lights up: the cyan reverse covers exactly the 3 characters of `( )` or `[ ]` (the ball or check reversed inside it), and the item’s name turns white. The rest of the row stays black. The same in dialog box lists, the color grid and a Config checkbox, so a lit mark always means “fire changes this” and the white name says what it belongs to.

**Notices and Working boxes**

**Status bar or box?** A wait is any time the program is busy and can’t be used until it finishes. If the job normally takes less than 2 seconds, it shows an Alert in the status bar (Saving: Settings) and then a Done. If it normally takes 2 seconds or more, or there is no way to know (a big folder, a network drive, dialing), it gets a Working box. Reading what goes in a new screen has its own timing, below. The 2 seconds is a starting point, to be changed if it feels wrong in real programs.

**Draw the screen first, then load what goes in it.** Before a program reads something for a new screen, it draws that whole screen: title bar, status bar and keys. Only the middle is empty, and the status bar says what it’s doing. Then it loads the contents. There is never a blank screen, or one with parts missing, while something loads. If that takes a while, the Working box comes over that screen:

- **On an Ultimate,** after 1 second, so quick folders don’t make it flash.
- **From a C64’s own drives,** at once, because those are never quick.

<!-- -->

- **No Alert kind.** A plain notice that needs no answer (“Saved: Favorites”) goes in the status bar as a Done or Info message, never a dialog box. A dialog box comes up only when something needs an answer or went wrong.
- **Working, can be stopped** (reading a folder, searching): the task in the title (“Reading Folder”), what it works on (the path), and a live count in light green (“Entries 240”, or “Entries 240 of 454” when the total is known). One Cancel button, selected; ← and RUN/STOP cancel too.
- **Working, can’t be stopped** (saving, writing a file): no button and no Cancel, the line “Please wait.”, and ← and RUN/STOP do nothing. The box goes away by itself when the job is done.
- All Working boxes use the yellow frame, the 34-wide box and the dimmed screen, like every other dialog box.

**Progress bar.** Every Working box has a bar, 30 characters wide, on the row under what it works on, with the count under the bar. The checkerboard scrolls sideways (ck.fnt’s four sideways glyphs, one step a frame) so the box always shows it is alive.

- **Total known:** the done part fills solid light green from the left; the rest is a gray checkerboard, scrolling. Count: “Entries 198 of 454”.
- **Total not known yet:** the whole bar is a light green checkerboard, scrolling. Count: “Entries 198”. When the total becomes known, it switches to the filling bar.
- A Working box that can’t be stopped (Saving) gets the same bar, still with no Cancel.
- This is a progress bar only. Settings never use bars (see Numbers and levels).

### Crash screen

When a program catches something it can’t recover from (a BRK, a stuck loop), it shows one full crash screen. It uses the **C64’s ROM font**, not ck.fnt: memory can’t be trusted after a crash, and the QR code needs the ROM’s quarter-block characters (ck.fnt uses five of those slots for the media icons).

![The crash report screen in GUI Demo](images/crash-screen.png)

- **Frame:** a full-screen (40x25) Error dialog box with a **light red (pink)** frame, and “\<Program> Crash Report” reversed in the top edge (black on pink, easy to read). Error dialog boxes use light red frames everywhere.
- **Left:** the QR code, rows 3-19 from column 2, white on black, drawn 2x2 squares per cell with the quarter blocks. The white border is exactly 2 squares on every side; a 29-square code leaves a half cell over on the right and bottom, which is drawn black so the border looks even.
- **The QR holds the short link plus the error part:** `https://s.chriskewl.com/<code>?e=<ERROR>` (a one-letter parameter: the link goes to our own crash page, so it doesn’t need GitHub’s `body`). The link stays lowercase; the error part is all capitals, digits and `-` so the QR can store it in its compact mode, which keeps the code at **15 cells** (29x29) with room for an error part of up to 30 characters. The short code is a **crash-tagged code** for that program: it opens our own crash report page (no GitHub account needed) with the details in plain words, optional questions and contact fields, and a Submit button. Reports go straight to the program’s project; the page also offers an optional public GitHub issue.
- **Right (rows 4 to 18, one row in from the top and bottom of the code):** “Scan QR code to / report crash.” (yellow); “Can’t scan? / Type details at:” (light gray); the short link on two lines, `s.chriskewl.com` / `/<code>`, in the URL color, cyan (3), with a blank row between these groups; two blank rows; then the error details in five rows, the same rows as the form on the report page: Version / Build / PC, SP, P / A, X, Y / the screen name and its code. Names are orange (8), values **light red** (10), because the values are what people copy and orange is the darker of the two. Only what the report has, so there’s no build date or time.
- **Buttons (row 22, a blank row under them):** Restart (selected) and Quit, like any dialog box: cursor or joystick to choose, RETURN or fire to press. There is no carry-on: the program’s state can’t be trusted. **Restart** starts over for real: it puts the C64 back the way a reset leaves it, then loads the program again, pre-loader first, from where it was started. If that fails, the C64 resets. A cartridge just resets, and starts itself.
- **Sound:** the Error alert, if sounds are on.
- **The @ key, in test builds only.** On the main menu or main list, `@` runs a real BRK, so the crash screen, its report and Restart can be tried at any time. The report uses the test screen code, ZZ. A public release doesn’t have it, and in a text field it’s just a letter.
- The QR code is built at crash time (about 1-1.5 KB of code); each program keeps that code where a crash is least likely to reach it (for SIDAmp, the REU in Ultimate mode).

**Crash report format (the same for every program).** The error part is fixed so reports can be scraped and read by tools:

`VERSION-BUILD-SCREEN-PC-AXY-SP-P` (example: `1.0R2-07-NP-A41F-003F00-F1-B0`)

- VERSION: as shown on the top line, without spaces (`1.0R2`).
- BUILD: 2 hex digits, the program’s build counter, which goes up with every test build (it wraps after FF), so reports from builds that share a version can be told apart. It stays in this report and in the files even when a public release doesn’t show it (see The logo).
- SCREEN: a 2-letter screen code (below).
- PC: 4 hex digits. AXY: A, X and Y, 2 hex digits each, run together. SP and P: 2 hex digits each.
- At most **30 characters** (the format above is 29); one more and the QR grows to 17 cells. Nothing else goes in it: the error details on screen spell everything out for people. The screen, the report and the page may each show the parts in their own order; the order in the report never changes.

**Screen codes.** Standard screens use the same code in every program; each program adds codes for its own screens and lists them in its repo.

| Code | Screen | Whose |
| --- | --- | --- |
| BT | Boot / loading screen | every program |
| CF | Config | every program |
| HP | Help | every program |
| AB | About | every program |
| SV | Screensaver | every program |
| QT | Quit confirm | every program |
| PL | Playlist | SIDAmp |
| NP | Now Playing | SIDAmp |
| KB | Keyboard view | SIDAmp |
| LY | Lyrics | SIDAmp |
| FV | Favorites | SIDAmp |

A program’s own codes never reuse a standard one.

**Test reports:** the screen code `ZZ` is reserved for testing in every program, and the test string is `0.0T0-00-ZZ-DEAD-000000-FF-00` (version 0.0T0 is never shipped). Any report with version 0.0T0 or screen ZZ is a test and is archived without acting on it.

## Color and text

Color means the same thing in every program: a color is a role, not decoration. These are SIDAmp’s choices, using the C64’s color numbers.

| Role | Color | Example |
| --- | --- | --- |
| Border and background | Black (0) | every screen |
| Top Line facts | Dark gray (11) | CPU 64MHZ, REU 16MB (only when CPU and REU is on) |
| Program name | Up to the program | the program’s own choice; SIDAmp: SID in white, AMP in yellow |
| Ordinary items | Light gray (15) | songs, files |
| Places you can go into | Light blue (14) | folders |
| The way back | Yellow (7) | <- UP |
| Marked items | Red (2) | the favorite heart |
| Key caps | Cyan (3), reversed | F1, F2 |
| Key labels | White (1) | Play |
| A key that does nothing now | Dark gray (11), its cap and its word | F4 Favs with no favorites |
| Hint line | A name light gray (15); a fact or a hint mid gray (12); Inverted flips the same colors | see Hint line |
| Unsaved changes | A yellow (7) \* | beside a changed setting, and beside Config on the key bar |
| The selected item | Reversed cyan bar | the cursor in a list |
| Something to find or wait on | Yellow (7) | a search waiting for its page |
| Nothing found, an error | Light red (10); FAILED in the pre-loader is red (2) | a search with no match |

**The three grays, one job each:**

| Gray | Meaning | Examples |
| --- | --- | --- |
| Light gray (15) | Something you can use or press | values, list items, buttons at rest (reversed light gray bar: action buttons, OK / Cancel) |
| Mid gray (12) | Decoration, to tell things apart, and hints | `[ ]` `( )` `< >` frames, separator lines, the scroll bar’s track, the hint line |
| Dark gray (11) | Grayed out: can’t be used now | disabled rows, keys that do nothing now |

**Forms vs. screen pages.** The three-gray rule is strict on **forms** (settings screens, dialog boxes, pickers): there, dark gray means grayed out, and its only other use is a small detail symbol sitting on something that already uses mid gray, for contrast (the drop-down’s ↓ inside its mid gray brackets). On normal **screen pages** (playlist, Now Playing, About, the top line facts on row 0) dark gray is free to use however the screen needs. Selected always means cyan, whatever the gray was.

**Text rules**

- **Title Case** for menu items, setting names and choices: Music Drive, Play Mode, Loop All.
- **American spelling** in everything the program shows: color, not colour.
- **Character set:** mixed case, through the shared ck.fnt font (see Character set below).
- **Short and plain:** messages fit the status bar (38 characters). Say what happened and what to do: No Songs Here, F2 For Another Drive, not Error 62.
- **Names that don’t fit** are cut, never wrapped, and never cut in the middle of a word on a title bar.
- **Credits** name people the way they asked to be named, with their website when they have one.

### Character set (ck.fnt)

Everything a Chris Kewl program writes itself uses one shared font, ck.fnt; content from files (title cards, lyrics, PETSCII art) keeps the C64 font it was made in.

- **ck.fnt** is the C64’s lowercase set with our own characters (version 1): heart ($74); right arrow ($5B) and down arrow ($60), which with the C64’s own ← ($1F) and ↑ ($1E) make all four arrows; a transport set for players, picture viewers and mini players: play ($6C), pause ($7B), previous ($7C), next ($7E), stop ($7F); and two patterns that complete the half checkers: top ($6A) and right ($DE), beside the C64’s left ($5C) and bottom ($68); and all four positions of both diagonal stripes, so stripe backgrounds can scroll smoothly. In scroll order: ╲ $5F, $F0, $DF, $F1 and ╱ $E9, $F2, $69, $F3. The checkerboard scrolls too: sideways $66, $DC, $5E, $E8; up and down $66, $EA, $5E, $E6 (diagonal checker scrolling flickers, so use stripes for diagonal motion). Animation slots: $F0, $F1, $F2, $F3, $DC, $E8, $EA, $E6 are made for animating. Like every other ck.fnt character they are fixed: programs never redraw them. A program that needs a different animated background loads its own character set for that screen. Icons fill the same box as capital letters (columns 1-6, rows 0-6). Every other character keeps its normal C64 code. 2 KB with the reverse half; the same file in every program.
- **Used for everything the program writes itself:** menus, lists, key bars, messages, Help, Config, About.
- **Content from files keeps the C64 font it was made in.** Title cards and other uppercase PETSCII show in the C64’s uppercase set; lyrics and other lowercase text show in the C64’s lowercase set. The rows they occupy switch font (a raster split); the rest of the screen stays ck.fnt. The lowercase set and ck.fnt differ in only nine normal characters, so lyric rows look seamless. A font switch covers a whole row: one character set per row, so our icons can only appear on ck.fnt rows, never beside a card or a lyric line. Play shows green; pause shows yellow and blinks 1 second on, 1 second off (50 frames each way on PAL, 60 on NTSC).
- **Why:** a scan of 1,075 CGSC title cards, all of DC Star and CPR (521 cards, 287 stereo parts, 434 lyrics) and 48 .SAX files found that title cards use 27 uppercase-set graphics ck.fnt doesn’t have, often reversed; DC Star and CPR’s quarter-circle border corners alone are on about 1 card in 4. And lyrics use every graphic in the lowercase set, including the five slots ck.fnt reuses: 19 DC Star and CPR lyric files use stripes at 94, 95 and 105. No slot is free in other people’s content, so their content keeps its own font.
- **Translation table (fallback):** where a font switch can’t happen (a line of card text inside a list), a 128-byte table maps uppercase-set codes to the closest ck.fnt character: letters to capitals, lines and blocks to the same pieces, missing graphics to the nearest match.
- **Our own icons** go in ck.fnt’s slots; since only program text uses ck.fnt, they never clash with content. Slot rules: thin left and right bars are always $65 and $67 (the C64 also has copies at $74 and $6A, which ck.fnt reuses). Codes 128-255 stay reversed copies by default, because highlighting adds 128; a reversed copy that duplicates another character or is never highlighted may be freed for a new character (two are left over, $EE and $FD; each shows a small numbered box, so if one ever appears on screen it marks a wrong character code; they are reserved for future standard characters, and programs may not use them, not even in their own copy of the font). Letters, digits, punctuation, our icons, the check mark and the bar pieces always keep their reversed copies. Checker patterns are never reversed: reversing a checkerboard just gives the other one ($5E ↔ $66), so keep checkers off rows that can be highlighted and recolor them instead.
- **Radio ball ($C0 and $DD).** `$C0` is the radio button’s ball, copied from the C64 uppercase set’s full circle (`$51`): 6x6, columns 1-6, rows 1-6, the same place as Stop. `$DD` is its reversed copy, for the highlighted row: the slot is already in the reversed half, so adding 128 would land on `$40` (the line), and the highlight code writes `$DD` instead. Both slots are fixed.
- **Ellipsis ($EB and $ED).** `$EB` is a one-character `…` (three 1-pixel dots on row 6, columns 1, 3 and 5); `$ED` is its reversed copy for the highlighted row, for the same reason as the radio ball. Both slots are fixed.

## Keys and navigation

The same key does the same job in every program, and the key bar always shows what each F-key does on this screen.

**Main screen F-keys** (SIDAmp’s playlist)

The C64 has four function keys; SHIFT turns each into its even-numbered partner. So each physical key holds a pair of related jobs: the frequent one unshifted (F1, F3, F5, F7: the key bar’s top row) and its less frequent partner with SHIFT (F2, F4, F6, F8: the row under it). Quit needing SHIFT also keeps it from being pressed by accident.

| Key | Kind of job | SIDAmp | Other programs (ideas) |
| --- | --- | --- | --- |
| F1 | Go: the main action on the selection | Play | Connect, Start, Show |
| F2 (SHIFT) | Where: the place things come from | Disk | Board list, drive, folder |
| F3 | Extra: a second way to start | Random | Dial a random board, random game, slideshow |
| F4 (SHIFT) | View: what the list shows | Favs / List | Favorites, recent, all |
| F5 | Config | Config | Config |
| F6 (SHIFT) | About, Thanks, Testers | About | About |
| F7 | Help | Help | Help |
| F8 (SHIFT) | Quit | Quit | Quit |

F1-F4 hold the program’s own jobs of those kinds; a program with no job of a kind leaves that key off its key bar rather than reusing it.

**Key priority.** Unshifted keys come first (one press, no SHIFT), top to bottom of the key bar, then the shifted ones:

1. F1: primary
2. F3: secondary
3. F5: third
4. F7: fourth
5. F2: fifth
6. F4: sixth
7. F6: seventh
8. F8: eighth

F5 (Config), F7 (Help), F6 (About) and F8 (Quit) are fixed, so a program’s own jobs go on F1, F3, F2, F4, in that order of importance. Anything that destroys data never sits on F1 and always asks with a Confirm dialog box.

F5, F6, F7 and F8 must mean Config, About, Help and Quit on every main screen. F6 is About only there: on any other screen it’s up to the program.

**Inner screens** (Config, Help, About, Now Playing, anything opened from a main screen) follow three rules:

1. **<- is always Back.** The <- key (top left) leaves any inner screen, and RUN/STOP always does the same: the two keys mirror each other on every screen and in every dialog box. Nothing else means Back.
2. **The key that opens a screen closes it.** F5 opens and closes Config; F7 opens and closes Help. So F7 means Help everywhere, inside Config too.
3. **Cursor keys do the moving.** Up/down picks an item; left/right steps a number. RETURN opens a drop-down, flips a checkbox or steps a number forward.

An inner screen’s key bar shows only what that screen adds. About and Quit belong to the main screens, so they are never on an inner screen’s key bar. F6 is up to the program there, and its word on the key bar says what it does; a program with no use for it leaves it off. F6 closes About, and F8 does nothing. Help stays where it helps with that screen: F7 in Config opens Help at the Config page. Config, for example:

```text
 F1 Save   F3 Undo   F5 Back   F7 Help
```

**Back is on the key bar once**, on the key that opened the screen: F5 in Config, F6 in About, F7 in Help. On a screen with page keys it goes at the right end (column 31). <- and RUN/STOP always work too, on every screen, and every program’s Help lists both as Back.

**Screens with pages** (Help, About, Thanks, Testers) put the page keys on the key bar’s top row: **- Prev** first (column 1), **+ Next** beside it (column 11). A key with nowhere to go is dark gray, key and label: Prev on the first page, Next on the last. Back is at the right end (column 31), whichever F-key it is. The hint line stays free.

```text
 -  Prev   +  Next             F7 Back
```

**Other keys**

- **Cursor keys** move the selection. **RETURN** opens or starts what’s selected.
- **Letters and digits** in a list jump to the first match as you type (a FIND: bar shows the text). DEL takes a letter back.
- **+ and -** turn pages in a long list, and in Help and About (where left and right do too). In Config they jump to the next or last group, with its heading at the top.
- **H** shows help on screens where letters have jobs (Now Playing).
- **\*** marks or unmarks a favorite (see Favorites).
- **C= + a key** is for less common jobs (SIDAmp: C= HOME sets the Music Folder).
- **↑** (the up arrow key, next to RESTORE) starts the screensaver right away on any screen. That includes a live terminal. Only in a text box does it type its own character (see Standard screens).
- **RUN/STOP** cancels what’s going on (a long read, a wait), and is Back on an inner screen. It never quits the program.
- **RESTORE** does nothing, so a stray press can’t crash or exit. A program that switches the KERNAL out sets the NMI vector in the RAM underneath too ($FFFA), not just $0318, or RESTORE can still crash it at that moment.
- **Joystick:** handled by the shared Joystick module (see Joystick module below). Without the module, a program has no joystick support.

### Joystick module

One shared module, the same in every program that uses it, lets a controller do everything the keyboard can on a menu screen, Config included. It is loaded only when Config has the joystick on; without it there is no joystick support. It suits picture viewers, players and games; a terminal program doesn’t need it.

**Config: the Joystick group**

- **Joystick:** On / Off.
- **Port:** Port 2 by default. Port 1 is allowed, but its hint warns that on a C64 a joystick in port 1 can type stray keys (that port shares wires with the keyboard).
- **Buttons:** 1 Button, 2 Buttons or 3 Buttons. Buttons 2 and 3 are read through POTX and POTY.
- **Buttons group:** one row per action (Press, Menu, Back) showing its button. Highlight a row and press fire: a box asks for the new button (see Press a key); press the one you want and it confirms, e.g. Menu Is Button 2 (Done).
- **Hold Time:** < 1 Sec >, 1.5, 2, 2.5 or 3 Sec, 2 by default. One time for every hold: Fire to open the Menu, and Left to leave the Test Joystick box.
- **Test Joystick:** its own row, with a blank row above it. Opens the Test Joystick dialog box.

**Actions**

| Buttons | Press | Menu | Back |
| --- | --- | --- | --- |
| 3 | Fire | Button 2 | Button 3 |
| 2 | Fire | hold Fire for the Hold Time | Button 2 |
| 1 | Fire | hold Fire for the Hold Time | Back is the first item in the Menu list |

- **Press** acts as RETURN, **Back** as ←, and the stick as the cursor keys (repeating while held).
- **Menu** opens a Choice dialog box listing the current screen’s key bar jobs (Play, Random, Config, Help, Disk, Favs, About, Quit), then Cancel, so every F-key job is reachable from the controller. With 1 button, Back is added at the top and the highlight starts on the first real job.
- Holds are timed in frames: 2 seconds is 100 frames on PAL, 120 on NTSC.

**Test Joystick dialog box**

- The stick as our four arrows in a cross (all four the same distance from the center), and each button as a reversed label with its job under it (Fire / Press; Button 2 / Open Menu; Button 3 / Go Back). With fewer buttons, two lines under Fire spell out the hold, with the time that is set: Hold for 2 Sec / to open a Menu.
- Dark gray = not tested yet. Yellow = held right now. Light green = tested and working; it stays green after you let go, and turns yellow again whenever it’s pressed.
- Holding Fire past the Hold Time turns those two lines green instead of opening the menu, so the timing can be checked.
- Closing works like any dialog box: holding the stick Left for the Hold Time (Left means back, like ←, and Fire keeps only its own two jobs, Press and Menu), or ← and RUN/STOP on the keyboard. The Back button only tests itself until everything is green; after that, letting go and pressing it again closes the box. The box says so: Exit: ← or hold Left 2 Sec., with the time that is set. Once everything is green it adds the Back button: Exit: Button 3 or ←, / or hold Left 2 Sec. A hold always shows how far along it is: a third of the way (but never before half a second) the line says Keep holding to go back; once the time is up the left arrow flashes on and off (a third of a second each), the Ding plays, and the line says Let go of Left to go back. Letting go is what closes the box; letting go sooner does nothing. The program waits until everything is let go before it goes on, so the press that closed the box doesn’t also act on the next screen. If anything is still untested, a Confirm replaces the test box and names what’s left (Not everything was tested: Down, Left and Button 2.) with Close / Keep Testing, the highlight on Keep Testing; Keep Testing brings the test back with its greens kept. Everything green closes straight away.
- **Spell it out.** Anything a person has to hold, or can’t see the result of, is explained in a short sentence with its time (Hold for 2 Sec to open a Menu), not a label (Hold: Menu).

**Parked for later:** typing with a controller (an on-screen keyboard for search and text fields).

**Confirming:** anything that deletes, overwrites or quits asks first. F8 Quit always asks, every time, so a wrong key pressed while sorting out a problem can’t end the program: a Confirm dialog box whose highlight starts on Stay. Quitting resets the machine, clearing as much leftover memory as it can. F1 saves without asking and stays on the screen (Saved: Settings, as a Done item). Leaving Config never asks; if settings aren’t saved, Quit says so and offers Save (saves, then quits), Quit and Stay (see Config).

## Standard screens

Every program has these six screens, built the same way.

1. **Pre-loader (the boot screen).** Linux style, because it makes problems easy to spot: the logo, name and version in a fixed area at the top, then one line per step as it happens (LOADED MAIN.OBJ, REU: 16 MB, DRIVE 11: SOFTWARE IEC), each marked OK (green), WARN (yellow) or FAILED (red), with a spinner while it works. A step that fails stops cleanly with its line on screen, never a blank screen. The logo and its words follow The logo, below. The build line there (2026-12-21 10:58) lets a report or screenshot show exactly which build it came from.
2. **Help (F7).** Numbered pages of key lists: the key on the left, what it does on the right, in Title Case. The page number shows on the status bar (Page 1/4). + and - or cursor left and right turn the page, and the key bar shows - Prev and + Next. Help and About pages never hold settings or choices, so left and right are always free to page; F7, <- or RUN/STOP closes Help.
3. **Config (F5).** The Options layout: one long list of settings in groups that scrolls, with a scroll bar. Cursor up/down picks a setting; RETURN opens or flips it, and left/right steps a number. + and - jump by group. A setting works as soon as it’s changed; one that only works after a restart says so.
   - **A changed setting** shows a yellow \* to its left until it is saved or put back. F3 Undo puts the highlighted setting back to its saved value; F3 is gray when that setting hasn’t changed.
   - **F1 Save** saves and stays (Saved: Settings, as a Done item).
   - **Leaving never asks.** F5, <- or RUN/STOP just leaves, and the changes stay on. While any setting isn’t saved, F5 Config wears a yellow \* right before its word on every key bar that has it (`F5*Config`). It goes away when the settings are saved or put back.
   - **Quit is the only place that asks,** because that’s where changes would be lost: Save, Quit or Stay, with the highlight on Stay.
   - **A setting changed somewhere else** (a key that switches a list’s columns) counts the same way.
   - **A note under a group** (“Gray settings need an Ultimate.”) takes no room when it doesn’t apply: neither it nor the blank row above it.
4. **About (F6).** The first page is laid out the same in every program, with a System button that opens System Properties (see The About screen). Then pages for Credits, Thanks and Testers. Pages turn as in Help.
5. **Messages.** Short messages go on the status bar as an Alert, Warn or Done item (see Bars and status messages). Anything longer, any question and any error gets a dialog box (see Dialog boxes).
6. **Screensaver.** Every program that can sit idle has one. Logo is the first choice and the default: the program’s whole logo block, its logo and its words with the build line, moving as one piece (see The logo). It starts after 2 minutes by default; both are Config settings. Nothing else draws while it’s on: no cursor, no message, no clock. Any key or joystick move ends it and brings the screen back exactly as it was.
   - **Screensaver key:** the up arrow key (↑, next to RESTORE) starts the screensaver right away on any screen, even when Saver Delay is Off. While you type in a text box, the key types its own character instead. A live terminal is not a text box: the key starts the screensaver there too, and a program that needs to send ↑ to the other side picks a different key for that. It is a master key, so it can’t be assigned to anything else. Every program’s Help lists it.
   - **Screens people read or watch:** the screensaver doesn’t start by itself on a screen people look at without pressing keys, such as lyrics or meters. Each program decides which screens those are. The screensaver key still works there.

### The logo

Every program has its own logo, the same one on the boot screen and in the Logo screensaver. It’s made of PETSCII, the program’s own characters or sprites, each program’s choice, so every program can have a look of its own.

```text
 column 0       89
        LLLLLLLL SIDAMP V1.0 R1                <- row 0  name and version
        LLLLLLLL CGSC SIDPLAYER                <- row 1  what it is
        LLLLLLLL BY CHRIS KEWL                 <- row 2  credit
        LLLLLLLL                               <- row 3  blank
        LLLLLLLL 2026-12-21 10:58              <- row 4  build line
                                               <- row 5  blank
        [  OK  ] C64 ULTIMATE, PAL             <- row 6  the first step
```

**The build line** is the date and time the program was built, the same on the boot screen, in About and in the Logo screensaver. A test build has its build number in front: `BUILD 214 2026-12-21 10:58`. A public release, release candidates included, leaves the number off this line: `2026-12-21 10:58`. One switch when building picks test or public. About always shows the build number, in public releases too, on a row of its own, so a bug report can name the exact build. The build number goes up by one with every build and keeps counting through the small steps (v1.2 Build 139, v1.22 Build 162). It starts again at 1 only at a new minor or major version (v1.3 Build 1, v2.0 Build 1).

**Test build file names:** the short program name, the version, then b and the build number, like `STU-v0.45-b143.d81`. The version is the one the screen shows now, not the next one. The build number is the same one the build line and About show, with no leading zeros. There is no “nightly” or “test” in the name: the b part says it isn’t a release. Release files have no build number in their names.

- **Size:** at most 8 columns by 5 rows, in columns 0-7 and rows 0-4.
- **Why 8:** each step’s mark, `[  OK  ]`, is 8 columns wide too. Column 8 stays blank, and every word on the screen, beside the logo and in the steps under it, starts in **column 9**.
- **A narrower logo is centered** in the 8 columns. An even width (8 or 6) centers exactly; with an odd one, the extra column goes on the left.
- **A logo from a program’s own characters:** each program picks which of the C64’s stock PETSCII characters it redraws for its logo, up to 40, from the ones its loading screen and Logo screensaver don’t use. They’re redrawn in a copy of the C64’s own font in RAM, never in ck.fnt. 40 cover the whole 8 x 5 area, 64 x 40 pixels, with one color for each character. Every other character stays the C64’s own. It works on any C64 and can’t disturb a drive.
- **A sprite logo** uses up to 8 sprites, in the same 8 x 5 area, and sits still. It goes off when the loading screen does. C64U 2600 is the one to copy: `drawlogo` in its `startup.asm`.
- **Sprites and drives don’t mix** (workaround W13). C64U 2600 can keep its sprites on because it loads through an Ultimate’s command interface. A program that loads from a drive turns them off for that, and shows a logo made of characters in their place, so the spot is never empty.
- **What counts as a drive:** anything on the IEC bus, including SD2IEC and an Ultimate’s emulated drives and Software IEC folder. Loading through the command interface doesn’t, so sprites can stay on.
- **In the Logo screensaver** the block keeps the same spacing: the logo, one blank column, the words, build line included. It sits still and jumps to a new place every 10 seconds, always whole on the screen. Sprites move together with the words.

### The About screen

Page 1 is the same formula in every program, so everybody knows where to look.

```text
 column 1         17
  QQQQQQQQQQQQQQQ                           <- row 3   the QR code, rows 3-17
  QQQQQQQQQQQQQQQ GUI Demo v1.23            <- row 4   name and version
  QQQQQQQQQQQQQQQ CBM Text GUI Standard     <- row 5   what it is
  QQQQQQQQQQQQQQQ by Chris Kewl             <- row 6   credit
  QQQQQQQQQQQQQQQ Build 178                 <- row 7   build number
  QQQQQQQQQQQQQQQ 2027-01-02 00:42          <- row 8   build date and time
  QQQQQQQQQQQQQQQ
  QQQQQQQQQQQQQQQ Free Software:            <- row 10  license
  QQQQQQQQQQQQQQQ GPL-3.0                   <- row 11
  QQQQQQQQQQQQQQQ
  QQQQQQQQQQQQQQQ [  System   ]             <- row 13  the button
  QQQQQQQQQQQQQQQ
  QQQQQQQQQQQQQQQ
  QQQQQQQQQQQQQQQ Info and Updates:         <- row 16
  QQQQQQQQQQQQQQQ chriskewl.com             <- row 17

  Scan with your  Every button works.       <- row 19  the program's own two lines
   phone camera   We pressed them all.      <- row 20
 ------------------ Page 1/2 ------------------
 - Prev     + Next                 F6 Back
```

- **The QR code** opens `https://chriskewl.com` and is the same one in every program, in the same place. It starts in column 1, level with the start of the lines above and below it.
- **Words** start in column 17 and have 22 columns.
- **Rows 19 and 20 belong to the program,** in light red: a joke, a quip, a thank you. Up to 22 characters each.
- **System** is the only button, so it is always lit. RETURN or fire opens System Properties.
- **The other pages** follow with + and -: Credits, Thanks, Testers, whatever the program has.

**System Properties** has the facts, in two groups:

- **This Program:** Program, Version, Build Number, Build Date, and Settings (where they are saved: This Disk, This Cartridge or /Flash/saves).
- **This Computer:** Computer, CPU, REU, each SID’s address and chip (up to four get a row each, more go two to a row), the drives the program uses, and Video (PAL or NTSC).

Its key bar has only <- Back, at the right end, and that goes back to page 1. F6 and RUN/STOP do the same. On screen it’s always a computer, never a machine.

### Favorites

Every program with favorites handles them the same way.

- **\*** on an item adds it at once, with no question, and says so on the status bar (Favorited: After All).
- **\*** on a favorite asks first, in every list: a Confirm dialog box titled “Remove Favorite”, the item’s name in white, a blank row, “Are you sure you wish to remove this from Favorites?” in light gray, then Remove / Keep with the highlight on Keep. Afterward the status bar says Removed: After All.
- **The setting:** “Ask to Remove”, a checkbox in Config’s Favorites group, on by default. Its hint: “Ask before \* removes a favorite.” With it off, \* removes at once.
- **The full list** marks each favorite with a red heart in the blank column before its name. F4 says Favs, dark gray when there are none.
- **On an item’s own screen** (Now Playing), a favorite shows as a heart and the word Favorite, or Fav, in the middle of the status bar. Each program uses the one that always fits. \* adds and removes there too, asking the same way, and Help lists \*. F4 is free for the program’s own job, but it never changes favorites. \* does that.
- **The favorites view** (F4) is titled with the list’s name, then Favorites: “Playlist: Favorites”, “Games: Favorites”. It has no hearts, because everything in it is a favorite, and F4 says List. The same item stays selected going in and out when it is in both. Removing the last favorite goes back to the full list.

### Screens with their own job

Some screens can’t use the bands and layouts as they are, because their job needs the screen another way. They may break the layout rules, but only as far as the job needs, and they keep the rest.

| Screen | Its job needs | What changes | What stays |
| --- | --- | --- | --- |
| Terminal (StrikeTerm) | The remote system’s text on as many rows as possible | The body takes the whole screen; status moves to a single line or below the screen. Letters, RETURN and cursor keys go to the remote system, so the program’s own jobs move to C= + key and the F-keys. | <- or RUN/STOP still gets you out to a menu; F7 Help; colors keep their roles on the program’s own lines. |
| Now Playing (SIDAmp) | Song details, time and voices updating live | The Live view layout; some letter keys get jobs (H help, \* favorite). | The same bands, <- Back, F7 Help. |
| Pictures, screensaver, title cards | The whole display | All bands hidden while it shows. | Any key brings the screen back exactly as it was. |
| Game menus (C64U 2600) | A big, picture-led list | The Pick list may show one item per row with art. | Cursor + RETURN to pick, <- Back, F7 Help, F8 Quit. |

**The rule for any new one:** say in its program’s notes what it changes and why, and keep <- Back, F7 Help and the color roles unless the job truly can’t.

## Settings and files

Settings live in one plain-text file a person can read and fix by hand.

- **The settings file** is `<PROGRAM>.INI` (SIDAMP.INI). One setting per line, `NAME=VALUE`, a CR at the end of each line: `DRIVE=30`, `PLAY=LOOP ALL`, `SAVER=LOGO`.
- **Missing or unknown lines** get the default, so an old INI still works with a new version and a broken one never stops the program.
- **Saving** replaces the whole file: delete, write, then read it back and compare. A save that fails says why on the status bar, and the settings keep their yellow \*.
- **Data kept per folder** uses the program’s name too (SIDAMP.FAV, SONGTIME), so files from different programs never collide.
- **Program parts** loaded by the pre-loader, the main program included, are `.OBJ` files next to the program (MAIN.OBJ, HELP.OBJ). The pre-loader finds them in whatever folder the program started from. Each one ends with its version and build number, in public releases too, so a mix of old and new files is caught before it can crash. The pre-loader stops at the file that doesn’t belong: a public release says DOESN’T MATCH THIS RELEASE, a test build gives both build numbers, and both say COPY ALL THE FILES AGAIN. A file that arrives with its end missing is loaded again, up to 3 tries, before any of that (see Working with an Ultimate).
- **File names** stay within 16 characters, so they work on every drive, including the 1541.

**Where settings are saved**

| The program was started from | F1 saves to | The backup goes to |
| --- | --- | --- |
| A disk or a folder on a plain C64, or on an Ultimate with its command interface off | That disk or folder | None: the Saving rows are gray |
| A folder, a disk or a disk image on an Ultimate | `/Flash/saves/` | That folder or disk |
| A cartridge on an Ultimate | `/Flash/saves/` | `/saves/` on the SD card, or on a USB stick when there’s no card |
| A cartridge without the Ultimate’s command interface | The cartridge’s own chip | None |

- **Why the Flash Disk:** it’s in every Ultimate, always in the same place, with no card or stick needed. But an update of the Ultimate can erase it, so a backup is a good idea.
- **Each Ultimate has its own settings; the backup is shared.** Several computers can run the program from one network folder. Save a backup on one of them, and the others offer to use it the next time they start.
- **Only settings go there.** Whatever belongs with the user’s files (favorites, song times) stays with those files.
- **The same file in both places:** the same name and the same lines.
- **Save To** is a choice in Config’s Saving group: **Flash Only**, the default, or **Flash+Disk**, which saves both every time without asking.
- **The first save asks once.** When there’s no backup yet and Save To is Flash Only, the first F1 asks “There is no backup yet.”, with Save Backup / Flash Only and the highlight on Save Backup. The answer is for that save only, and the program never asks again.
- **Load Backup** and **Save Backup** are two buttons on one row at the end of the group. Save Backup saves both copies, and asks “Replace the backup settings?” when there’s one already. Load Backup asks “Load the backup settings?”, and they take the place of the current ones. In both, the highlight starts on Cancel.
- **Ask If Newer** is a checkbox, on by default. At the start, when the backup was saved later than the Flash copy, the program asks “A newer save has been found.”, with Use Newer / Keep Current and the highlight on Keep Current. Keep Current is remembered for that save, so it asks again only when a newer one comes along.
- **No Flash copy, but a backup:** a new computer, or an update erased the Flash Disk. The program asks “Saved settings were found.”, with Use Saved / Use Defaults and the highlight on Use Saved.
- **These questions come up over the main menu,** after it’s drawn, and only one of them at a start.
- **Dates are for the program, not for people.** Each save has its date and time in the file, from the Ultimate’s clock (`SAVED=2026-12-31 21:35:40`), and the program compares those. It never shows them. `KEPT=` is the newer save that was turned down, and `ASKED=1` means the first save has asked.
- **USB sticks:** the stick itself first, then its partitions. Never write to a partition with an `EFI` folder: a PC starts from it.
- **A cartridge’s own chip** is written every time as well. On a real GMod2 board it keeps the settings with the power off. On an Ultimate it only lasts until power off, so the program says so.
- **A newer program’s file is left alone.** The first line is `FORMAT=2`, and the number goes up when the settings change in a way an older program would get wrong. A program that finds a higher number than its own uses the defaults and doesn’t write over the file: Can’t Save: File Is Newer.
- **Changing over:** the first version of a program that saves this way still reads the settings file it used before, so nobody loses their settings.

**What a save says**

| Message | Role | When |
| --- | --- | --- |
| Saved: Settings | Done | One place only: a disk, or a cartridge’s own chip |
| Saved: Flash | Done | An Ultimate, with Save To on Flash Only |
| Saved: Flash and Disk | Done | Both copies. A cartridge’s SD card or stick counts as the disk. |
| Saved: Flash, Not on Disk | Warn | The backup couldn’t be written |
| Saved: Disk, Not in Flash | Done | The Flash Disk couldn’t be written, so the backup has the settings |
| Backup Loaded | Done | Load Backup worked |
| No Backup Found | Warn | Load Backup found nothing to load |
| Saved Until Power Off: UCI Is Off | Warn | A cartridge on an Ultimate with its command interface off |
| Can’t Save: Write Protected | Warn | Also Disk Full, No Disk, File Is Newer, and Drive Error with its number |

**Settings rows: one control for each kind**

| Kind of setting | Control | Looks like | Keys |
| --- | --- | --- | --- |
| On / Off | Checkbox | `Autostart   [✓]` | RETURN or fire flips it |
| A named choice | Drop-down: opens the radio list | `Play Mode   Loop All ↓` | RETURN or fire opens the list; OK puts the pick back |
| A number or level | Stepping | `Volume   < 7 >` | Left and right step it; the hint gives the range |
| Free text or any number | Text field | `Name   Cottonwood BBS` | Typing or RETURN edits it (see Text entry) |

- **The selected row:** the label turns white and the **value** gets the reversed cyan bar (one space of padding each side), because the value is what the keys change. The label never gets the bar on a settings screen; the full-width bar is for lists of names.
- Labels line up in one column; every value, checkboxes included, starts in the value column.
- The drop-down’s ↓ is dark gray at rest and part of the cyan bar on the selected row; the stepping < > always shows.

* **Drop-downs line up.** All drop-downs on one screen share one width: the longest choice of any of them, plus the ↓. The ↓ sits in the same column on every row, and the selected drop-down’s cyan bar covers the whole field, arrow included, so the bar is the same size on every drop-down row.
* **Gray (disabled) rows:** a setting that doesn’t apply right now is dark gray, label and value. The cursor and its cyan bar **skip** it; it comes back as soon as it applies.
* **Fold dependent settings together first.** Before graying a row out, see if it belongs inside another setting’s choices: the second SID’s address is a choice of Second SID (None, $D420, $D500, $DE00…), not a separate row. Gray rows are for what can’t be folded in.
* **No read-only facts on settings screens.** Every row on a settings screen is something you can change. Facts (REU size, firmware version) go in System Properties (see The About screen) or an Info group.

**Too long for its field:** a value that doesn’t fit is cut and ends in the one-character `…` (trailing spaces trimmed first), with at least one space before a drop-down’s ↓. The full text shows in the list, or wherever there is room. Text fields keep their ← / → arrows while editing. A folder or file path is the exception: it keeps its end and starts with the … (…Star Trek/), because the folder it ends in matters most. The boot screen’s ROM font has no …, so there a long path starts with three periods.

**Where the ellipsis goes:** only on single values (a drop-down, a text field at rest, a title, a status-bar message), never more than one per row. Names in a list are cut silently to the column width, with no `…`, so a dense list doesn’t fill with dots; the **highlighted** item shows its full name on the hint line (cut with … only if it’s too long even there).

**File and folder picker**

- **The field:** on a settings screen, a folder or file setting shows its path with a **→** at the right end (“goes to another screen”), next to the drop-down’s ↓. RETURN or fire opens the picker at the current value.
- **The screen (full screen):** row 2 `Drive` with a drop-down (the radio list of drives: Usb0, Usb1, SD Card, Flash, Temp, Drive 8-11, FTP Server; it scrolls if long); row 3 blank; row 4 the full path in light gray; row 5 blank; from row 6 the contents in **two columns of 18**, starting in column 1, 13 rows deep. ← UP in yellow, folders in light blue, files in dark gray in a folder picker (shown so you know you’re in the right place, never pickable). Scroll bar in column 38.
- **Keys:** cursor moves (past the bottom or top flips the page), + / − jump a page, typing letters jumps by name, RETURN opens a folder, RETURN on the ← UP entry goes up one, **F1 Use This Folder** picks the folder you’re in, the ← key and RUN/STOP leave the picker and keep the old value. Status bar: item count and Page n/N. Picking a drive jumps to its top folder.
- **A file picker** is the same screen: files in light gray and RETURN on a file picks it.

**Press a key (key and button capture)**

- **The field:** each action shows its key in yellow (the key color in hints). Selected: the value gets the cyan bar like any setting.
- **RETURN or fire** opens a yellow-framed Working box: “Press the new key for \<action>.” and a green “Waiting…”. The next key pressed becomes the key. **← and RUN/STOP cancel.** Any key that isn’t a master key can be assigned, SPACE included; a master key is refused with a Warn (Master Key: Can’t Be Used).
- **Never assignable:** the master keys, whose jobs the program sets, never the person using it. They are ← and RUN/STOP (Back), ↑ (the screensaver), RETURN (press or open), the four cursor keys (move) and all the F-keys, F1-F8 (each program chooses its own jobs for F1-F4; F5-F8 are Config, About, Help and Quit on every main screen). RESTORE is locked too: it does nothing in any program. SHIFT, C= and CTRL are modifier keys, so none of them can be set by itself.
- **Already used:** a box asks “\<key> is already \<other action>. Swap them? \<other action> gets \<old key>.” with Swap / Cancel, so two actions never share a key and none is left without one. After a swap, a Done message: “Swapped Two Keys”.
- **Joystick buttons** use the same box: “Press the new button for \<action>.”, with the \[1\] \[2\] \[3\] boxes from the Joystick module.
- A **Default Keys** row at the end of the group puts every key back, after a Confirm.

**Color picker**

- **The field:** a drop-down showing a 2-column swatch in the color (a reversed space), the color’s name and the ↓. Black, invisible on the black screen, shows as two dark gray ╲ stripe blocks (`$5F`).
- **The list:** a standard 34-wide dialog box with all 16 colors in two columns of 8, in C64 order (0-7 left, 8-15 right): `( ) ██ Name`, one column between the mark and the swatch. Cursor up, down, left and right move around the grid; RETURN or fire moves the ball; OK / Cancel as usual.
- **Short color names** wherever space is tight: Black, White, Red, Cyan, Purple, Green, Blue, Yellow, Orange, Brown, Lt Red, Dk Gray, Mid Gray, Lt Green, Lt Blue, Lt Gray.

**Frames on settings rows:** every control shows its frame all the time: `[✓]` checkbox, `[Loop All   ↓]` drop-down (fixed width per screen, ↓ inside the right bracket), `< 7 >` number (natural width for now). Frames are mid gray, values light gray, the ↓ dark gray, the check green. Selected: the whole frame lights up cyan and the label turns white.

**Typing numbers:** every `< >` number field also takes digits. The first digit replaces the value, the next ones are added on (1 then 2 = 12); DEL takes the last digit off. A digit that would go past the range is refused (Warn message with the range). When the field is full (as many digits as its largest value has) the cursor moves on to the next field. Left and right still step it.

**Set Time and Set Date**

- **The field:** `Time [9:05 AM →]`; RETURN or fire opens the box.
- **Set Time:** “Time now:” at the top shows the result as you change it; then Hour `< 9 >`, Minute `< 05 >`, and in 12 Hour style an inline pick-one pair `(●) AM   ( ) PM`; then Set / Cancel. 24 Hour style has no AM / PM.
- Up and down move between the parts and the buttons; left and right step; digits type (“Left and right: 1 to 12. Or type it.”). Minutes always 2 digits; hours follow the time format rules.
- **Set Date** works the same way with Month, Day and Year, laid out in the chosen date style.

**Action buttons in a form**

- A button that does something right away (Test Connection, Scan Drives, Default Keys) sits in the value column on its own row, with a blank row above it, at the **end of its group**, after the fields it uses.
- At rest: a reversed **light gray** bar with the word in Title Case, centered; selected: cyan. The hint line says what it will do (“RETURN tries the connection now.”).
- RETURN or fire runs it: a Working box (progress bar, Cancel if it can stop) while it runs, then the result in the status bar (Done, or Warn if it failed). No extra dialog box for a simple result.
- It doesn’t save the form; F1 Save is separate.
- **Two buttons that belong together share a row** (Load Backup and Save Backup): 15 columns each, starting in columns 3 and 20. Cursor left and right move between them, coming down the list lands on the right-hand one, and the hint line changes with the button.
- **A module’s row** has its checkbox, with a Settings button beside it when there’s something to set up: `Demo   [✓]   [ Settings ]`. Cursor right moves to the button, and it opens that module’s own settings. It’s gray while the module is off.
- Anything that destroys data (Delete BBS, Clear Favorites) asks with a Confirm dialog box first, and is never F1 or the first row of a group.

**List editors (add, reorder, delete)**

- A list the user keeps (a BBS dialing list, a playlist) has F3 Add (opens the item’s form), F2 Reorder and F4 Delete (asks with a Confirm). RETURN keeps doing the list’s own job (dial, play).
- **Reorder is its own dialog box:** “Pick a board, then move it.” with the list inside. RETURN picks the selected item up: it becomes a **white bar** (the active, working color) with a yellow ↑ before it and ↓ after it, and the status bar shows a yellow Moving alert. Up and down carry it, the others shift to make room, so you always see the real order; RETURN drops it. Pick up and drop as many as you like, then **OK** keeps the new order and **Cancel** throws all of it away. A long list scrolls inside the box with its scroll bar.
- **Single-column lists are centered** as a block (numbers and names together, names on one straight left edge), with their heading centered above. Two- and three-column lists stay left-aligned; Config label-and-value rows stay as they are.

**Numbered lists in a dialog box:** the numbers start in the box’s normal text column (one column in from the frame, under the first letter of the question). With 1-9 items they are flush (`1.`). With 10 or more, numbers are right-aligned so the dots line up: 1-9 get one space in front (`  1. `), 10+ start flush (`10.`). The names always start one column after the widest number.

## Hardware and drives

One build runs on every machine the program supports: it finds out what the machine has and uses the best of it, and says what it found.

| Hardware | Rule |
| --- | --- |
| Stock C64, 1541 | Each program decides what it gives a stock C64: everything, some or nothing (see Program requirements). If it’s nothing, its must-haves say so, and the pre-loader halts. |
| REU | Used when present (caches, big files, more room); its size shows on the boot screen and in System Properties. Not required for the core job unless it’s on the program’s must-have list. |
| C64 Ultimate / Ultimate 64 / Ultimate II+ | The command interface, turbo speed and the Ultimate’s drives are used when found. |
| Turbo CPU | Speed shows on the boot screen and in System Properties. Timing-critical code (music, raster effects) must still run at the right speed. |
| Drives | Any device 8-30: 1541, SD2IEC, Software IEC, the Ultimate’s drives and folders. Drive numbers are never hard-coded. |

- **One build for every device.** The disks and the IEC folders hold the same files, and the program decides at run time. The cartridge is the same source and the same build number, built once more, because its parts come from the cartridge and not from a drive.
- **Degrade, don’t fail.** Without the REU or the Ultimate, the feature that needs it goes quiet or dims its key, and the program says why once.
- **Settings can name a feature the machine lacks** (Music Drive: Ultimate with no REU): the program falls back and keeps the setting for the machine that has it.
- **Test order:** VICE first, then a real C64 Ultimate, then every setup in the program’s requirements table, then testers.

### Program requirements

Every program draws its own line: what a stock C64 gets, and what needs more. It can give a stock C64 everything, a part, or nothing. The line is decided before the program is built, and it’s easy to find.

**A stock C64** is the 1982 machine: 1 MHz, 64K, one SID and a 1541. No REU, no turbo, no Ultimate.

Each program fills in this table. This one is the plan for SIDAmp v1.0 R3:

| Setup | What it gets |
| --- | --- |
| Stock C64 | Some: plays songs, with playlists and folders |
| C64 with an SD2IEC (not tested yet) | Some: the same, with room for many more songs |
| C64 with an REU (512K) | Everything except songs with 3 to 8 parts |
| C64 with an SD2IEC and an REU (512K, not tested yet) | The same, with room for many more songs |
| C64 with an Ultimate II+ (REU on) | The same as with an REU, and it can also be the music drive |
| C64 Ultimate or Ultimate 64 (REU on) | Everything, with up to 8 SIDs, and it can also be the music drive |
| Turbo CPU | Not Needed, except for songs with 3 to 8 parts and for skipping 10 seconds in a song |

- **The answer for each setup** is Everything, Some (and what), Nothing, or Not Needed.
- **Rows are real setups.** List each one that changes what people get, combinations included. Leave out the ones that don’t matter to the program.
- **Name the amount:** the smallest REU (512K) or the slowest turbo (40 MHz). Other needs get their own row: a second SID, a modem, the Ultimate’s command interface.
- **Respect real REUs.** People still use the originals: the 1700 (128K), the 1764 (256K) and the 1750 (512K). Each program names the smallest REU it needs, and aims as low as it can, down to 128K. With less than that, it works as if there were no REU, and says so.
- **Storage and memory are different needs.** An SD2IEC or Pi1541 gives room for files. An REU gives room to work. One never stands in for the other.
- **An SD2IEC isn’t a 1541 inside.** A program that runs its own code in the drive has to work without it there, or say that it needs a real 1541.
- **An Ultimate II+ counts as an REU and storage in one.** It doesn’t make the C64 faster, so it never meets a turbo CPU requirement. It adds the command interface and exact 1541 drives, which an SD2IEC doesn’t have.
- **On an Ultimate, a .cfg file can turn on what the program needs:** the REU, its size, the command interface, and the turbo on machines that have one. It sits beside the program with the same name (`sidamp.prg`, `sidamp.cfg`) and works when the program is started from the Ultimate’s menu. It isn’t saved to flash. The program still checks what it has, because people can start it without the .cfg.
- **Every row is tested on the real thing before a release.** An emulator on a PC doesn’t count, but the 1541 built into an Ultimate does count as a 1541. The program has to start, do what the row promises, and save its settings there. Until then the row says “not tested yet”, and a release never promises a row that hasn’t passed.
- **The pre-loader keeps the line.** What the smallest setup must have is a must-have in `needs.h`, so a machine below the line gets the halt screen, with what’s missing and how to fix it. The rest are nice-to-haves.
- **People see it before they download:** the table is in the repo’s README and on the release page.
- **The line only moves with a new version,** and the changelog says so.

**Placing the line**

1. Say in one sentence what the program is for.
2. Find the smallest setup that can do that well. Anything smaller gets Nothing.
3. Whatever that sentence needs stays on that setup, even if it’s slower there.
4. Everything else can need more, unless it costs almost nothing.

### The pre-loader

The file the user starts is a small pre-loader. It looks at the machine first, and nothing else loads until it knows the program can run. It is the same code in every program; only its table of needs changes, with each item marked must-have or nice-to-have. The order is always:

1. **Logo and build line.**
2. **Check the machine:** computer and PAL or NTSC, REU and its size, every SID, the Ultimate’s command interface. One line each.
3. **Compare with the table.** A missing nice-to-have gets a WARN line that says what the user loses (NO ULTIMATE: NO FOLDER PICKER). A missing must-have gets a FAILED line with what the program needs, what the machine has (NEEDS 40 MHZ, HAS 1) and how to fix it. All missing must-haves are shown at once, then it halts: THIS PROGRAM CAN’T RUN HERE, NOTHING WAS LOADED, and any key resets the machine. There is no way to continue.
4. **Find and load the files,** one line per file. With a big enough REU every part goes there; without one, parts load when they’re needed, and a screen that takes a moment to load says so on the status bar (Loading: Config). Parts this machine can’t use are skipped.
5. **Turbo on, last of all,** then the speed is measured and shown (CPU: 64 MHZ). Loading always runs at normal speed, because a real drive needs exact timing.
6. **Start the program.** It gets everything the pre-loader found and doesn’t check again. The finished screen stays up 1 second, or 2 if there was a WARN; nothing waits for a key.

- **The main job is never interrupted to load a screen.** A key whose screen would have to load from a drive right then is gray, cap and word, until the job is done (a song, a call, a file transfer). With an REU it’s never gray for this reason. Help for the screen you’re on always works, because it loads together with that screen.
- **Check every REU transfer,** and repeat it if it didn’t arrive (workaround W1).
- **The loading screen keeps the C64’s own font** for as long as any of it is on the screen. The program clears the screen or turns the display off first, and only then switches to ck.fnt.
- **No dialog box over the loading screen.** While the loading screen is up, a problem gets a WARN or FAILED line there, with the real reason. A dialog box waits until the screen is cleared and ck.fnt is on: drawn in the C64’s own font, its capitals come out as graphics.
- **Every SID is found,** up to 8. Oscillator 3 of a real SID reads 0 while its test bit is on, then counts up steadily (an ARMSID differs: workaround W9). An empty address can’t do that, and a copy of another SID moves that one too. The search covers `$D420`-`$D7E0` and `$DE00`-`$DFE0`, but skips `$DF00` and up when there’s an REU or the command interface, and both pages in a cartridge.
- **Turbo comes late on an Ultimate.** It keeps the turbo off for about 2.6 seconds after it starts a program, whatever the program asks for. Step 5 waits for it, up to 3.5 seconds from the start (workaround W8).
- **Nothing is drawn in the borders until the turbo is on,** about 3 seconds after an Ultimate starts the program. Drawn sooner, border bars flicker until it arrives. The screen itself, all 40 x 25 characters, can be drawn right away. The program measures the speed to know the turbo is on; it never just counts seconds. If the turbo doesn’t come on, the borders stay empty.
- **A program that can’t run without turbo** checks the speed in step 2, so nobody sits through a load only to be told no. It turns the turbo off again to load, and back on in step 5.
- **With the turbo on,** time things by the screen or a timer chip, never by counting loops, and turn the turbo off while anything loads from a drive or saves to it, from OPEN to CLOSE (workaround W2).
- **GUI Demo’s pre-loader is the one to copy**: `boot.c`, `loader.s`, `load.s` and `handoff.h` hold the code, and `needs.h` holds the table. A new program changes the table, the logo and the list of files. `gdhalt` shows the halt screen on any machine.

### Working with an Ultimate

What we learned the hard way, on official firmware (C64 Ultimate 1.2.1, Ultimate 64-II 3.16). Its faults, and the way around each one, are under Workarounds.

- **The command interface is off** until the user turns it on (Command Interface, in the Ultimate’s C64 and Cartridge Settings). A cartridge finds the drives only when it’s on.
- **Names on the Software IEC drive:** a sequential file gets `.seq` added in the folder. A program that writes the same file through the command interface uses that name too (`SIDAMP.INI.seq`).
- **The time:** DOS command `$26` (GET_TIME) gives the Ultimate’s own date and time, like `2026/12/31 21:35:40`. The dates in saves come from it, so the Ultimate’s clock has to be right.
- **Restarting in code:** the KERNAL’s IOINIT switches BASIC back in, so code at `$A000`-`$BFFF` can’t call it. Writing `$37` to `$01` does the same, so a reset has to run from lower memory. A cartridge’s ROM at `$8000` only shows while `$01` is `$37`.
- **Line ends in cc65:** on the C64, write `\n` for a CR. `\r` and `\x0D` come out as a line feed.

### Workarounds

A workaround is a step around a fault that isn’t ours to fix, in firmware, a drive or a chip. Each one is listed here until it’s no longer needed, like a known error in ITIL.

- **Each has a number** (W1, W2), and a number is never used again. Code, docs and mail name it together with its report: `WORKAROUND W1 (#1329)`. That way every place is easy to find once the fault is fixed.
- **Open** means not fixed yet. **Fixed in Nightly** means the fix is only in Gideon’s nightly builds, not in an official release. We test nightlies on an Ultimate 64-II. The C64 Ultimate has its own firmware from Commodore, so a fix reaches it separately, and it has its own column. **Permanent** means the hardware or firmware is made that way, so the workaround stays.
- **A workaround can go** when official firmware has the fix for every machine it affects, and our own test passes without it. From then on the program says which firmware it needs. Chris decides, and the entry moves to a Retired list with the version that dropped it.
- **The list is checked before every release** of the standard.
- **Found a new one?** Mail gui-standard: what happens, on which machine and firmware, how to see it, and the link to the report.

Status on January 1, 2027. Official firmware is 1.2.1 on the C64 Ultimate and 3.16 on the others.

| No. | Problem | Ultimate 64 and Ultimate II+ | C64 Ultimate |
| --- | --- | --- | --- |
| W1 | The REU drops out for a moment after a program starts | Fixed in Nightly ([#1329](https://github.com/GideonZ/1541ultimate/issues/1329), [#1293](https://github.com/GideonZ/1541ultimate/pull/1293)) | Not seen |
| W2 | Files go bad at turbo speed, with JiffyDOS | Open ([#1204](https://github.com/GideonZ/1541ultimate/issues/1204)). An Ultimate II+ has no turbo | Open |
| W3 | A program can’t ask which folder it was started from | Fixed in Nightly ([#1185](https://github.com/GideonZ/1541ultimate/issues/1185)) | Open |
| W4 | A file can arrive short from the Software IEC drive | Open, cause not known. It may be [#1120](https://github.com/GideonZ/1541ultimate/issues/1120) | Open |
| W5 | Network folders are remembered | Open ([#1226](https://github.com/GideonZ/1541ultimate/issues/1226)) | Open |
| W6 | Asking about a file can fail when the file is there | Fixed in Nightly ([#1321](https://github.com/GideonZ/1541ultimate/issues/1321)) | Open |
| W7 | A network folder stops listing after about 241 entries | Fixed in Nightly ([#1230](https://github.com/GideonZ/1541ultimate/issues/1230)) | Open |
| W8 | Turbo comes late | Not reported. It looks intended. An Ultimate II+ has no turbo | The same |
| W9 | An ARMSID answers differently | Permanent | Permanent |
| W10 | The command interface can stop answering | Fixed in Nightly ([#1278](https://github.com/GideonZ/1541ultimate/issues/1278)) | Open |
| W11 | Testing only: reading the C64’s memory over the network spoils what’s loading | Open ([#1120](https://github.com/GideonZ/1541ultimate/issues/1120)). Nightlies also have [#1256](https://github.com/GideonZ/1541ultimate/issues/1256) | Open |
| W12 | The list of drives leaves out the network drive | Permanent, hidden on purpose | Permanent, hidden on purpose |
| W13 | JiffyDOS reads byte by byte three times slower with sprites on. Any C64 | Permanent | Permanent |
| W14 | A 1541 can refuse to save, with error 74. Any C64 | Permanent | Permanent |

**What to do**

- **W1, the REU drops out.** The firmware turns the REU off for about 0.1 ms, once. On our Ultimate II+ that came 7 ms to 3.2 seconds after the start, later with a cartridge image set. Anything sent to or from the REU right then is lost, with no error. So check every transfer: read the registers back, move the data, compare it with the REU’s own compare command (`$93`), and repeat it if it didn’t arrive. Don’t wait before using the REU: no wait is long enough to be sure. Code: `_reu_go` in `load.s`.
- **W2, files go bad at turbo speed.** A pause of more than about 8 ms between two bytes spoils the data, and the drive still says everything is OK. So stay at 1 MHz from OPEN to CLOSE, whether the program reads or saves. The command interface doesn’t use the serial bus, so this isn’t about files read that way.
- **W3, the start folder.** Ask for it first (DOS command `$15`): nightly firmware answers. If there’s no answer, search the drives for the program’s own files, skip copies from another version, and keep looking. A program started over the network gets no answer there either. Code: `find` and `files_here` in `boot.c`.
- **W4, a file arrives short.** Loading now and then ends early with no error. Check that the end of every file is there, and load it again if it isn’t, up to 3 tries. A test build shows a \* on the file’s line for each extra try.
- **W5, network folders are remembered.** The Ultimate keeps its own copy of files it read from an FTP folder, even after a restart. A new build can seem to be the old one, and a file read back after a save can be the version before it. So before the program reads its backup, it deletes the Ultimate’s copy of that file (its name ends in the file’s own name, in capitals when the IEC drive wrote it), through the second DOS channel. A file it just wrote isn’t read back from there; the drive’s answer is enough. Clear `/Temp/cache/ftp` before testing a new build from a network folder.
- **W6, asking about a file.** Put a zero byte after the name in the DOS command FILE\_STAT.
- **W7, long network folders.** Keep a folder that’s read over FTP under 240 entries.
- **W8, turbo comes late.** See The pre-loader, step 5: measure the speed, never count seconds.
- **W9, ARMSID.** With its test bit on, oscillator 3 of an ARMSID reads `$FF`, where a real SID reads 0. Once it runs it can skip up to 11 steps at a time. Code: `quiet` and `climbs` in `boot.c`.
- **W10, the command interface stops answering.** When an answer comes in several pieces, the Ultimate can miss the program’s “got it” and stay busy for good. So after each accept (`$02` to `$DF1C`), wait until bit 1 of `$DF1C` is 0 before looking for the next piece. And never wait forever: give up after 20 seconds, abort the command (`$04`), and say what didn’t work. Code: `_uci_ack` and `late` in `load.s`.
- **W11, reading memory while something loads.** This is for our tests and the C64 hub, not for the programs. A file loading from a drive can lose bytes with no error, and on a nightly so can an answer from the command interface. The gap can be in the middle of a file, where the check in W4 doesn’t see it. Don’t read the C64’s memory until the program has finished loading.
- **W12, the network drive isn’t in the list.** Listing `/` gives the SD card, the USB sticks, Flash and Temp, but not `/ftp`, though going there works. The firmware marks it as hidden on purpose, and a program can’t ask for hidden entries. So a folder picker or a search tries `/ftp` itself. Going through a whole network drive takes minutes, so GUI Demo looks 2 levels deep on every drive first, then 2 levels on the network, and only then 4 levels on the drives. Code: `find` in `boot.c`.
- **W13, JiffyDOS with sprites.** When a program reads or writes a file byte by byte, JiffyDOS turns the sprites off for every byte, and waits each time if any were on. Reading a 12K file that way took 6.3 seconds with sprites off and 20.1 seconds with them on. A normal LOAD isn’t slower. So turn all sprites off (0 to `$D015`) from OPEN to CLOSE, and keep interrupts from turning them back on. After turning them off, wait one full frame before OPEN: a sprite that is already being drawn can still spoil a byte, with no error.
- **W14, error 74 on a 1541.** When a program opens the directory with a file name (`$0:NAME`) that isn’t on the disk, and the disk has more than 8 files, every new file after that fails with 74, DRIVE NOT READY, and nothing is written. The original 1541 ROM and JiffyDOS’s 1541-II ROM both do it, the original 1541-II ROM doesn’t. So never open the directory by name: read all of it (`$`) and look for the name.

**What we’ve reported**

Everything we’ve logged with other projects for our Commodore programs, newest first. Search the project’s list before adding one, and add it here when it’s posted.

| Report | About | Status | Workaround |
| --- | --- | --- | --- |
| [1541ultimate #1329](https://github.com/GideonZ/1541ultimate/issues/1329) | The REU drops out after a program starts | Fixed in Nightly | W1 |
| [1541ultimate #1328](https://github.com/GideonZ/1541ultimate/issues/1328) | Request: update the firmware remotely | Open | None |
| [1541ultimate #1327](https://github.com/GideonZ/1541ultimate/issues/1327) | The overlay menu is missing from the video stream | Open | None |
| [1541ultimate #1277](https://github.com/GideonZ/1541ultimate/issues/1277) | A program’s palette also changes the Ultimate’s menu | Fixed in Nightly. Open on the C64 Ultimate | None |
| [1541ultimate #1230](https://github.com/GideonZ/1541ultimate/issues/1230) | FTP folders stop listing after about 241 entries | Fixed in Nightly. Open on the C64 Ultimate | W7 |
| [1541ultimate #1226](https://github.com/GideonZ/1541ultimate/issues/1226) | Cached FTP files are never refreshed | Open | W5 |
| [1541ultimate #1204](https://github.com/GideonZ/1541ultimate/issues/1204) | Files go bad at turbo speed | Open | W2 |
| [1541ultimate #1203](https://github.com/GideonZ/1541ultimate/issues/1203) | Request: a full-frame picture the C64 can write to | Open | None |
| [GTUltra #96](https://github.com/jpage8580/GTUltra/issues/96) | Request: support for .SAX music | Open | None |
| [ultimate64-manager #187](https://github.com/sandlbn/ultimate64-manager/issues/187) | A window opens and closes every 30 seconds | Closed | None |
| [SIDKick-pico #189](https://github.com/frntc/SIDKick-pico/issues/189) | Getting stereo out of a C64 Ultimate | Closed | None |
| [SIDKick-pico #188](https://github.com/frntc/SIDKick-pico/issues/188) | The name of a pin on the C64 Ultimate’s board | Closed | None |
| [1541ultimate #707](https://github.com/GideonZ/1541ultimate/issues/707) | Request: a VIC-II Kawari video mode | Open | None |

Reported by others, with our test results added:

| Report | About | Status | Workaround |
| --- | --- | --- | --- |
| [1541ultimate #1201](https://github.com/GideonZ/1541ultimate/issues/1201) | The Ultimate stops answering on the network around a hang-up | Open | None |
| [1541ultimate #1185](https://github.com/GideonZ/1541ultimate/issues/1185) | A program can’t ask which folder it was started from | Fixed in Nightly. Open on the C64 Ultimate | W3 |

### Missing hardware

- **Can’t run without it** (a must-have is missing): the pre-loader halts before anything loads (see The pre-loader). When changing one of the program’s own settings would fix it, the program starts and shows an Error dialog box instead. First what’s missing, in white (“Ultimate Mode needs a C64 Ultimate or Ultimate 64.”), then how to fix it, in light gray (“Turn on the Command Interface in the Ultimate menu, or pick a different Music Drive.”). Buttons: Settings / Quit.
- **Runs without it** (a nice-to-have is missing: second SID, REU, fast CPU): no dialog box. The pre-loader shows a WARN line, then the program starts and drops what it can’t do; the boot screen and System Properties show what it found. Settings that need the missing hardware are gray and skipped, with one dark gray note under the group saying why (“Gray settings need a fast CPU.”); a gray setting shows its off value.
- **Goes missing while running** (a drive switched off, a stick pulled): a Warn in the status bar (“Drive 9 Not Answering”); the program keeps running and tries again next time. An Error dialog box only if the current job can’t go on.
- Hardware is always checked before it’s used: never crash or hang because something isn’t there. Say what’s missing, never an internal error number.

**The facts for a bug report** are in System Properties, one press from About (see The About screen).

## Releases and credits

Every release is named, packed and credited the same way.

- **Versions:** before 1.0, plain tags (v0.5). Release candidates for 1.0 use R: tag `v1.0R0`, `v1.0R1` (no dash or space); the release title reads SIDAmp v1.0 R0. The program shows its version on the top line exactly as released: v1.0 R1. GUI Demo has no version of its own: it always carries the version of the standard it shows.
- **The version only changes when Chris says to cut one.**
- **Release files:** every program ships in at least the five packages under Release packages, all with the same version and build number. Any folder that would be empty gets a `.txt` file so every FTP program copies it. A Windows `.exe` is always zipped.
- **CHANGELOG.md** in the repo lists each release, newest first; it’s updated before the release goes up. Chris approves exactly what will be released, then a GitHub job in the repo publishes it.
- **Credits:** “by Chris Kewl” and chriskewl.com in the boot screen and About. Thanks and Testers pages name each person the way they asked, with their website. Work by others (a format, a routine, a font) is credited by name: Upic by Aleksi Eeben, for example. **DJ Wags** belongs to audio programs (SIDAmp and anything else about music or sound); elsewhere he only appears as an easter egg.

### Release packages

Every release has at least these five, except for Ultimate-only programs (below). `<name>` is the program and version, such as `sidamp-cbm-v1.0R1`.

| Package | File | What it’s for |
| --- | --- | --- |
| Software IEC folder | `<name>-softiec.zip` | The Ultimate’s own storage: C64 Ultimate, Ultimate 64 and Ultimate II+. Program and .OBJ files end in `.prg`, because the Software IEC drive needs it. |
| IEC folder | `<name>-iec.zip` | A folder used as a drive: VICE, and drives on a real C64’s IEC port such as SD2IEC and Pi1541. The same files with no `.prg` ending. |
| 1581 disk | `<name>.d81` | 3.5-inch disk image, 800K: the most room of the two disks. For a 1581, SD2IEC, the Ultimate or VICE. |
| 1541 disk | `<name>.d64` | 5.25-inch disk image, 170K: works almost everywhere. For a 1541, Pi1541, SD2IEC, the Ultimate or VICE. |
| Cartridge | `<name>.crt` | Starts right away with no disk to load. Holds the program only; the user’s files stay on a drive. The kind is GMod2, which has a small chip that keeps settings (see Where settings are saved). For the Ultimate, VICE and cartridges that run `.crt` files. |

- **Each package is its own download** on the release page, and so is the source code (`<name>-source.zip`), so people take only the one they need.
- **Ultimate-only programs:** a program that can’t run without an Ultimate may ship only the Software IEC folder, `<name>-softiec.zip`. Its release page says which Ultimate models it runs on, and that this is why there’s one package. A program that also runs on a plain C64 ships all five.
- **When a program needs more room:** add a CMD native partition, `<name>.dnp`, up to 16 MB with real CBM folders. A music player with its songs is the example. It’s an extra, never a replacement for the five.
- **Other extras:** a `.d71`, an Ultimate settings file (`<name>.cfg`) or tester notes, when they help.
- **Every release explains its files.** The release page and a `README.txt` in each zip list every file, what it’s for and who should pick it, in plain words. The page starts with the short answer: which file for which machine.
- **A missing package is named.** If one of the five isn’t ready, the release page says so and why.

**New program checklist (runbook)**

- [ ] Make the GitHub repo (chriskewl/\<program>).
- [ ] Chris makes a **crash-tagged** short link for it: `s.chriskewl.com/<code>`, which opens our crash report page for that program.
- [ ] Put the short code in the program’s crash screen and test it: scan the QR from a real crash screen and check that our crash report page opens with the details filled in.
- [ ] Short codes so far: SIDAmp (sidamp-cbm) = 63ba, GUI Demo (cbm-gui-standard) = 8a6d.

## Sound alerts

Every Chris Kewl program uses the same short sounds, so they sound the same everywhere, like ck.fnt. Each follows a meaning already in the standard: bright and rising for good news, low and falling for problems, and Press and Back as mirror images so you can hear whether you went in or out.

| Sound | What it is | When |
| --- | --- | --- |
| Move | a tiny, steady tick, no noise in it | the cursor or highlight moves |
| Press | two quick pulse notes going up | Press / RETURN picks something |
| Back | the same two notes going down | Back, ←, Cancel |
| Done | a rising two-note triangle chime | a Done message (Saved: Settings) |
| Warn | a low falling sawtooth buzz | a Warn message or an Error dialog box |
| Ding | one soft triangle note | a Confirm or Choice dialog box opens |
| Alert | a short rising sweep | something needs you (Autoplay In 27, Waiting For A Button), once, when it starts |

What plays at each Sounds setting:

| Sounds | Warn | Alert | Ding | Done | Move, Press, Back |
| --- | --- | --- | --- | --- | --- |
| Off | - | - | - | - | - |
| Warnings | yes | yes | - | - | - |
| Alerts (the default) | yes | yes | yes | yes | - |
| All | yes | yes | yes | yes | yes |

- **Alert is only for something that needs you.** Saving, loading and typing in a field show a yellow Alert item without a sound.
- **Always the same length.** Sounds run from the interrupt, not the main loop, so a busy program can’t stretch one.
- **Config:** Sounds: Off / Warnings / Alerts / All, Alerts by default. Sound Volume: Low / Medium / High, Medium by default.
- **Balanced:** every sound is set to about the same loudness; very short sounds (Move) get a little extra so they don’t seem quieter.
- **Volume without touching music:** the SID’s master volume also controls music, so sounds never change it. Each sound’s loudness comes from its own envelope (sustain level), set per sound and scaled by Sound Volume.
- **Small:** one SID voice, every sound under a third of a second.
- **Music always wins:** a program that plays music (SIDAmp) never interrupts it; no sounds play while a song is playing.
- Previews: GUI Demo plays every one on a real SID (Config, Sounds: All).

## Formats, timing and color

**Formats.** Common formats people know today, each a Config setting so users can match what they’re used to:

| Setting | Choices | Default |
| --- | --- | --- |
| Sizes | Blocks / KB and MB | KB and MB |
| Time | 12 Hour / 24 Hour | 12 Hour (4:58 PM) |
| Date | 12-16-1978 / 1978-12-16 | 12-16-1978 |
| Number Separator | 1,075 / 1.075 | 1,075 |

One exception: the build line (boot screen and About) always uses 1978-12-16 and 24-hour time, whatever the settings, so every report and screenshot reads the same. 12 Hour always shows AM or PM with no leading zero (4:58 PM, 9:05 AM); 24 Hour has no AM/PM and a leading zero (16:58, 09:05).

**PAL and NTSC.** Every timer counts in frames, and the standard gives both values (1 second = 50 frames on PAL, 60 on NTSC), as for the pause blink, the joystick holds and the 3-second message clear.

**Color is never the only signal.** Every meaning a color carries also comes through words or position (Saved: Settings says what happened; the highlight is a bar, not just a color), and where sound is on, the sound alerts carry it too.

## Parked for later

- Typing with a controller (an on-screen keyboard). First look at how joystick and controller systems handle typing today, then do it the way people already know
- Mouse module (1351)

PETSCII BBS screens as a second target. Most of the standard carries over (layout, colors, roles, bars, dialog boxes, keys); ck.fnt, font switching, sounds, the Joystick module and scrolling backgrounds would need fallbacks.
