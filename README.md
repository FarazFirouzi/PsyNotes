# PsyNotes VST3

**PsyNotes** is a modernized notepad VST3 plugin for DAWs (FL Studio, Ableton Live, Reaper, etc.) with full right-to-left (Farsi/Persian) BiDi support, multi-note tabs, typography & color controls, and an HTTPS link importer—saving notes directly inside each DAW project file.

## Build Your Ready-to-Use `.vst3` for Free (No Coding / No Visual Studio Needed)

1. **Unzip** `PsyNotes-VST3.zip` on your computer.
2. Go to [github.com/new](https://github.com/new) and create a new repository (name it `PsyNotes`, Public or Private).
3. On your new repository page, click **"uploading an existing file"**.
4. Drag and drop **all contents** from inside the unzipped folder (`CMakeLists.txt`, `README.md`, `Source/`, `web/`, and the `.github/` folder) into the upload box and click **Commit changes**.
   - **Important:** Make sure the `.github` folder is included! On macOS, press `Cmd + Shift + .` in Finder to show hidden folders starting with a dot (`.github`). On Windows, enable **View > Show > Hidden items** in File Explorer if needed.
5. Click the **Actions** tab at the top of your GitHub repository.
6. Wait ~5–8 minutes for **Build PsyNotes VST3** to show a green checkmark.
7. Click the completed workflow run, scroll to **Artifacts**, and download:
   - **Windows:** `PsyNotes-Windows-VST3`
   - **macOS (Apple Silicon & Intel):** `PsyNotes-macOS-VST3`

## Install in FL Studio

1. Unzip the downloaded artifact to get `PsyNotes.vst3`.
2. Copy `PsyNotes.vst3` into your system VST3 folder:
   - **Windows:** `C:\Program Files\Common Files\VST3\`
   - **macOS:** `/Library/Audio/Plug-Ins/VST3/`
3. Open FL Studio -> **Options > Manage plugins** -> **Find installed plugins**.
4. Load **PsyNotes** on any Mixer track. Your notes, tabs, formatting, and HTTPS links automatically save inside your `.flp` project file.

### FL Studio Typing Tip
If pressing letter keys triggers FL Studio's piano keyboard instead of typing in PsyNotes, click the **typing-keyboard icon** in FL Studio's toolbar to toggle it off, or click the **gear icon** on the PsyNotes wrapper window and enable **"Keep focus"** / disable **"Allow stealing keyboard focus"**.
