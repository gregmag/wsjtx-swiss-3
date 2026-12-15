# WSJT-SWISS 3 – Manual

WSJT-SWISS 3 is an edition of [WSJT-X](https://wsjt.sourceforge.io/wsjtx.html) 3.0.2 for the USKA **Swiss XMAS Contest**. During a contest QSO, the stations exchange their canton, e.g. **ZH** or **BE**. WSJT-SWISS 3 logs the QSOs, creates the Cabrillo log and submits it directly to the USKA.

Contest rules: https://uska.ch/contest/schweizer-contest-kw/

**Important:**

- WSJT-SWISS 3 is installed **next to** your normal WSJT-X. Your WSJT-X and its settings are not changed.
- Callsigns with a suffix (/P, /M etc.) and callsigns with four letters after the digit (e.g. HB9HSLU) do not work in the contest.
- Only WSJT-SWISS 3 shows cantons correctly, so the stations you work also need WSJT-SWISS 3.

---

## 1. Download

**[⬇ Download WSJT-SWISS 3 for Windows](https://github.com/gregmag/wsjtx-swiss-3/releases/download/v3.0.2-swiss5/wsjtx-3.0.2-swiss5-win64.exe)** (version 3.0.2-swiss5, file `wsjtx-3.0.2-swiss5-win64.exe`)

Older versions are on the [Releases page](https://github.com/gregmag/wsjtx-swiss-3/releases).

Browsers and virus scanners may warn about an unfamiliar installer. Check that the download comes from the project's Releases page and matches the version you intended to install before keeping or running it.

- **Chrome:** click "Keep", or in "Downloads" choose "Keep dangerous file".
- **Edge:** "Keep" → "Show more" → "Keep anyway".

## 2. Installation

1. Run the installer.
2. If the warning "Windows protected your PC" (SmartScreen) appears, verify the source and version. **More info** shows further details; **Run anyway** continues installation if you choose to proceed.
3. WSJT-SWISS 3 is installed in `C:\WSJTX-SWISS3`. In the Start menu it is called **WSJT-SWISS 3**.

After the contest you can remove it under **Windows Settings → Apps** (uninstall "WSJT-SWISS 3").

## 3. First start

### Taking over settings

On the first start, WSJT-SWISS 3 asks whether it should search your PC for the settings of WSJT-X or an earlier WSJT-SWISS version. Nothing is searched or copied without your confirmation.

1. Click **"Search"**.
2. The list shows all settings found, with callsign, radio and the date they were last used. Below it you see the details of the selected entry, e.g. sound cards and file location.
3. Select the entry you use for your station and click **"Import selected"**.

The settings are copied for WSJT-SWISS 3; the original stays unchanged. Before transmitting, check the **Radio** and **Audio** tabs under **File → Settings**.

You can choose the language of the WSJT-SWISS windows (Deutsch, Français, Italiano, English) at the top of the window. It also applies to the other WSJT-SWISS messages. The rest of the WSJT-X interface is in English.

### Choosing your canton

Next, WSJT-SWISS 3 asks for your canton. It is sent with every contest QSO. You can change it later under **File → Settings → Advanced**.

The Swiss XMAS mode is already switched on (**File → Settings → Advanced → Special operating activity: Swiss XMAS**), and you call "CQ XMAS".

## 4. Operating

1. Under **Mode**, select **FT4**.
2. Select **3.580 MHz (80 m)** or **7.055 MHz (40 m)** in the frequency dropdown. Both contest entries are labelled **Swiss**. Check the contest announcement before operating.
3. Click **Enable Tx** to call CQ, or double-click a station to answer it.

The canton exchange happens automatically during the QSO:

```
Station A (ZH)                 Station B (BE)
──────────────────────────────────────────────
CQ XMAS HB9AAA JN47
                               HB9AAA HB9BBB 1A BE
HB9BBB HB9AAA R 1A ZH
                               HB9AAA HB9BBB RR73
```

The "1A" before the canton is part of the message format and has no meaning.

Completed QSOs are entered in the contest log automatically, with **599** and the canton as report (e.g. "599 BE"). You can see the contest log under **View → Contest log**.

### Cantons, multipliers and dupes

The USKA rules count one point per QSO and one multiplier per canton **and band** (80 m and 40 m). A station counts once per band, in FT4 **or** FT8. Each day is a contest of its own.

WSJT-SWISS 3 shows this in the Band Activity, based on the contest log of the day and the current band (not on the ADIF log of all years):

| CQ line | Meaning |
|---|---|
| Magenta, `BE +MULT` | Canton not yet worked on this band: a new multiplier, the most valuable QSO. |
| Turquoise, `BE` | New station, canton already worked on this band. |
| Turquoise, `??` | Canton not known yet. |
| Grey, `BE DUPE` | Already worked on this band today, in FT4 or FT8: no points. |

A CQ carries only the locator. The canton comes from the **canton book**: WSJT-SWISS 3 remembers the canton each station sends in the exchanges heard on the band (e.g. `HB9AAA HB9BBB 1A BE`: HB9BBB is in BE). The book is kept from day to day and year to year (file `swiss_cantons.txt` in the log folder).

The status bar shows `Cantons 80m 14/26 · 40m 9/26`. A click on it (or **View → Swiss XMAS cantons ...**) opens the details: the cantons worked on each band, the points of the day, and for each canton missing on the current band the known stations of that canton not yet worked there. This helps to decide when to change band: a station worked on 80 m counts again on 40 m.

The **Best S+P** button works in FT4 and FT8: armed while you call, it answers the most valuable CQ of the period by itself, a new multiplier first, otherwise a new station, never a dupe.

### QSO log and QRZ.com

**View → QSO log ...** shows all logged QSOs (the ADIF log `wsjtx_log.adi`), newest first. The search field filters all columns: call, date, band, mode, grid. A click on a header sorts the column.

The buttons act on the selected QSOs, or on all QSOs shown when none is selected:

- **Export ADIF ...** writes an ADIF file. Without a QRZ.com subscription, import this file on QRZ.com (My Logbook → Settings → Import).
- **Send to QRZ.com** sends the QSOs not yet there. The **QRZ** column shows ✓ for those there (also when they were there already), **!** on an error (message as tooltip).
- **QRZ.com settings ...**: the **API key** of your logbook (on QRZ.com: My Logbook → Settings) and the option **Send every logged QSO automatically**.

QRZ.com allows its API only for logbooks whose owner has a subscription at the XML level or higher. Without one, sending is refused: use the ADIF export. The key is stored in clear in the settings file, like the other WSJT-X settings.

### Best S+P: choosing the right CQ

**Best S+P** works in FT4 and FT8, in the contest and in normal operation. Armed, it answers the CQ of the period with the best **value × chance**:

- **value**: a new multiplier or new DXCC first, then a new zone or grid, then a new station. In the contest a dupe is worth nothing; outside it, a station worked before keeps a small value;
- **chance**: a strong signal counts more than a weak one (a station you receive at −12 dB hears you about half the time). A station with a pile-up, busy with someone else, or called in vain in the last 5 minutes counts less.

The choice may change during the period, as long as your transmission has not started. The status bar shows the station chosen and its score.

**Giving up:** as soon as the station called is seen working someone else, the call stops ("X is working Y: stopped calling").

**Chaining** (View → **Best S+P: chain automatically**, off by default): after each QSO, or after 3 calls without an answer, Best S+P arms itself again and goes on with the next best CQ, enabling Tx. Stay at the radio: the HAM spirit of the rules asks for it.

### Even and odd periods

You transmit in the even or the odd periods (**Tx even/1st**) and receive in the others. While you call CQ you therefore do not hear the stations transmitting in your own period, and they do not hear you either.

- **Listening check:** after 3 CQs in a row without an answer, WSJT-SWISS 3 skips one transmission to listen to your own period. A line "Swiss XMAS: listening in own Tx period" shows it in the Band Activity. The stations heard appear with the usual colours, and **Best S+P** may answer a new multiplier. You can switch the listening check off under **View**.
- **Changing period:** WSJT-SWISS 3 remembers for 5 minutes in which period each station transmits. When clearly more is to be had in your own period (a new multiplier counts twice), the status bar shows **Change Tx period?** in red. A click switches **Tx even/1st**.
- In the cantons window, the stations in *italics* transmit in your own period: you do not hear them while you call CQ.

**New Call on Band** is enabled in the default highlighting scheme under **File → Settings → Colors**. It marks a callsign you have not worked on that band. Saved highlighting choices are retained when upgrading or importing settings; use **Reset Highlighting** or tick the option yourself if your existing profile has it disabled.

### Second contest day

The two digital contest days are separate contests with separate log submissions. You may work stations from the first day again on the second day.

If you start WSJT-SWISS 3 on a new day and the contest log still holds QSOs from an earlier day, the program asks:

- **"Export that log first"** – save the old log as a Cabrillo file (and submit it), then start with an empty log.
- **"Start a new contest log"** – start with an empty log right away.
- **"Keep the log"** – change nothing.

In every case the QSOs stay in your ADIF log file (`wsjtx_log.adi`).

## 5. Submitting the log

Submit within the deadline in the current contest rules.

1. Check **View → Contest log**, then choose **File → Submit log to USKA …**.
2. Review the current log's UTC date and your prefilled station details. The first time, add your name, address and email. These details are remembered. The callsign comes from **Settings → General**.
3. Click **Continue**. The program creates the Cabrillo file automatically and opens the submission window. You do not need to export a file or choose a folder first.
4. Check the QSO count, contest and confirmation email. For a December contest date, the matching digital contest is preselected when it is available. Otherwise select the correct contest.
5. Read the declaration, tick **I make this declaration**, and click **Submit log**.

At the end the window reports "USKA has received your log …", and you receive a confirmation with the log attached by email. If it does not arrive, check your spam folder.

An empty contest log cannot be submitted. If the portal reports warnings, review them before choosing **Submit anyway**; **Cancel** stops this attempt. Correct a rejected log in the application and start **Submit log to USKA** again to generate a fresh file.

Generated files are retained under **Cabrillo** in the WSJT-SWISS log directory, with a separate subfolder for every attempt. Open that directory with **File → Open log directory**. They can be used on the [USKA submission page](https://contestlog.uska.ch/submit) if direct submission fails. If the program says receipt is uncertain, check for the confirmation email before submitting again.

**File → Export Cabrillo log …** remains available for a separate backup. Review the details and click **Save**, then choose a `.cbr` filename. The save dialog starts in the WSJT-SWISS log directory and remembers the last successful export folder. After saving, **Submit to USKA now** submits that file; **Open submission page** opens the website; **Later** keeps the local copy without submitting.

## 6. Compatibility

| Situation | Result |
|---|---|
| WSJT-SWISS 3 ↔ WSJT-SWISS 3 | Contest with canton exchange |
| WSJT-SWISS 3 ↔ WSJT-X | Normal QSOs work; cantons are shown incorrectly |
| Normal FT4/FT8 QSOs outside the contest | As with WSJT-X; switch off "Special operating activity" for them |

## 7. Windows and screenshots

The [window reference](Window-reference.md) describes setup prompts, every Settings tab, contest logging, submission, export, additional displays and maintenance dialogs, with screenshots. Start with the contest workflow above; the reference also explains windows that are not needed for this contest.
