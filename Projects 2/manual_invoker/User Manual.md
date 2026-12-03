# 🖥️ ManualViewer Application — User Manual

---

## 📌 Overview

ManualViewer is a specialized PDF viewer designed for navigating technical manuals efficiently. 

- Chapter-based navigation with automatic page tracking
- Multi-language support (English / Chinese) with smart book switching
- Fast text search with highlighted results
- Continuous scroll and single-page view modes
- PDF text selection and copy support
- Clickable internal PDF links
- Persistent window layout (remembers size and position between sessions)
- Command line control for administrators and automated workflows
- Custom manual JSON loading at runtime via menu or CLI

---

## ⬇️ Installation

1. Download the ManualViewer deployed folder.
2. Extract the contents to your preferred location.
3. Ensure a `manuals.json` file is present in the same folder as `ManualViewer.exe`.  
   _(If you don't have one yet, see the [Admin section](#️-advanced-features-for-administrators) to generate it.)_
4. Run `ManualViewer.exe`.

---

## 🖼️ Application Interface Overview

When you open ManualViewer, the window is divided into three main areas:

```
┌──────────────────────────────────────────────────────────────┐
│  TOOLBAR (Top)                                               │
│  [Language ▼] [Manuals ▼] [Search Box 🔍] [Zoom +-] [Pages] │
├──────────────────┬───────────────────────────────────────────┤
│                  │                                           │
│  LEFT PANEL      │           PDF VIEWER (Center)             │
│                  │                                           │
│  • Chapter List  │   (Rendered PDF pages are shown here)     │
│    (Table of     │                                           │
│     Contents)    │                                           │
│                  │                                           │
│  • Search        │                                           │
│    Results       │                                           │
│                  │                                           │
├──────────────────┴───────────────────────────────────────────┤
│  STATUS BAR (Bottom) — current page, zoom level, manual name │
└──────────────────────────────────────────────────────────────┘
```

- **Toolbar (Top):** Language selector, manual selector, search input, zoom controls, page navigation.
- **Left Panel:** Switches between Chapter List and Search Results. Can be closed and re-opened via the toolbar button.
- **PDF Viewer (Center):** Displays the rendered PDF. Supports scroll, zoom, text selection, and clickable links.
- **Status Bar (Bottom):** Shows the current page number, total pages, zoom %, and active manual name.

---
## 📋 Version History  [‼️LATEST‼️]

### Version 2.0.2 _(Current)_
- Added PDF text selection and copy support
- Added Continuous scroll view mode alongside Single Page mode
- Added page selector input for direct page jumping
- Improved search result accuracy and highlighting in both view modes
- Search results now clear automatically when loading a new PDF
- Chapter panel now tracks and highlights current page while scrolling
- Fixed search results not displaying correctly in some cases
- Fixed buttons not visible in Dark Mode
- Fixed display issue when switching view modes with a zoom level active
- Fixed chapter jump reliability (re-verified for both view modes)
- Fixed some PDFs parsing with 0 chapters
- Added persistent window layout (position and size saved on close)
- Language combo-box now auto-loads the same book in the new language
- Added toolbar button to re-show Chapter panel after closing
- Single-instance enforcement: CLI invocations reuse the running window
- Chapter panel highlight follows after command-line jump
- Fixed jumping via chapter in Continuous view mode
- Made internal PDF links clickable with correct chapter/page routing
- Changed CLI custom JSON flag from `--manualinfo` to `-j` / `--json`
- Added **File → Load Custom Manual JSON** option in the GUI menu

---
## 🔍 Main Features
---

### 1. Manual Selection

**How to use:**
1. Click the **"Manuals"** dropdown button in the toolbar.
2. Select your desired manual from the list.
3. The PDF loads automatically in the viewer.

**What it does:**
- Shows all available manuals organized by name for quick access.
- The left panel resets to the Chapter List for the newly loaded manual.
- Search results from any previous manual are automatically cleared.

---

### 2. Language Switching

**How to use:**
1. Find the **Language** dropdown (English / Chinese) in the toolbar.
2. Select your preferred language.
3. The manual list updates automatically.

**What it does:**
- Filters and displays manuals for the selected language.
- If the currently open manual has a counterpart in the new language, it will **automatically switch to the same book** in the selected language — no need to re-select manually.

---

### 3. Chapter Navigation

**How to use:**
1. Open a manual.
2. View the **Table of Contents** in the left panel.
3. Click any chapter name to jump directly to it.

**What it does:**
- Provides quick access to all sections of the manual.
- As you scroll through the PDF, the **chapter highlight in the left panel automatically follows** the page you are currently on, so you always know where you are.
- Works correctly in both **Single Page** and **Continuous** view modes.

**Re-opening the Chapter Panel:**
- If you close the left panel, click the **"Chapters" tool button** in the toolbar to bring it back.

---

### 4. View Modes

**How to use:**
- Use the **View Mode** button in the toolbar to toggle between:
  - **Single Page Mode:** One page displayed at a time.
  - **Continuous Mode:** All pages rendered in a continuous vertical scroll.

**What it does:**
- In **Continuous Mode**, pages flow top-to-bottom and you can scroll freely through the entire document.
- In **Single Page Mode**, one page is rendered at a time; use navigation buttons or arrow keys to move.
- Chapter jumps, link clicks, and search jumps all work correctly in both modes.
- Zoom level is preserved when switching modes.

---

### 5. Page Navigation

**How to use:**
- Enter a **page number** directly in the page input box in the toolbar and press Enter to jump.
- Click the **◀ (Previous)** and **▶ (Next)** buttons to move one page at a time.
- Use the **scrollbar** on the right side of the viewer to drag through pages.
- Use **Left / Right Arrow keys** on the keyboard.

**What it does:**
- Gives multiple ways to navigate through document pages precisely and quickly.

---

### 6. Text Search

**How to use:**
1. Click the **search box** in the toolbar (or press `Ctrl+F` to focus it).
2. Type your search term and press Enter.
3. Results appear in the **left panel** as a list.
4. Click any result to jump to that location in the PDF.

**What it does:**
- Finds all instances of the search term in the currently loaded manual.
- **Highlights matching text** directly on the PDF page in both Single Page and Continuous modes.
- Search results are automatically **cleared when a new manual is loaded**, so results always belong to the current document.

---

### 7. PDF Text Selection & Copy

**How to use:**
1. Click and drag your mouse over text in the PDF viewer to select it.
2. Press `Ctrl+C` to copy the selected text to your clipboard.

**What it does:**
- Allows you to extract text directly from PDF pages for use in other applications.

---

### 8. Clickable PDF Links

**How to use:**
- Click on any **internal hyperlink or cross-reference** visible in the PDF.

**What it does:**
- Automatically jumps to the corresponding chapter or page referenced by the link.
- Works in both Single Page and Continuous view modes.

---

### 9. Zoom Controls

**How to use:**
- **Zoom In / Out:** Click the **(+)** and **(−)** buttons in the toolbar.
- **Fit to Width:** Click the fit icon to auto-fit the page to the panel width.
- **Zoom Percentage:** Select a preset zoom level from the dropdown.
- **Mouse Scroll:** Scroll the mouse wheel to zoom in / out.

**What it does:**
- Adjusts the document view for comfortable reading at any screen size.

---

### 10. Custom Manual JSON Loading (Runtime)

**How to use:**
1. In the menu bar, go to **File → Load Custom Manual JSON**.
2. A file picker dialog will open.
3. Select your custom `.json` file.
4. The manual list reloads automatically from the selected file.

**What it does:**
- Allows loading a different set of manuals at runtime without restarting the application.
- Useful when working with project-specific or customer-specific manual sets.

---

### 11. Persistent Layout

**What it does:**
- ManualViewer **remembers its window size and position** from the last session.
- On the next launch, the window is restored to exactly where you left it.
- No configuration required — this happens automatically.

---

## ⌨️ Shortcut Controls

| Shortcut | Action |
|---|---|
| `Ctrl+F` | Focus the search box |
| `Ctrl+O` | Open file dialog |
| `Left Arrow` | Previous page |
| `Right Arrow` | Next page |
| `Mouse Scroll Up` | Zoom In |
| `Mouse Scroll Down` | Zoom Out |
| `Ctrl+C` | Copy selected text |

---

## 🛠️ Advanced Features (For Administrators)

---

### Generate New Manual Index

Open a Command Prompt in the folder where `ManualViewer.exe` is located and run:

```sh
ManualViewer.exe --parse "./manuals/" --output "./manuals.json"
```

**What it does:**
- Scans all PDF files in the specified folder and its subfolders.
- Extracts chapter / table-of-contents information from each PDF.
- Creates a `manuals.json` index file used by the viewer.
- No GUI is shown during this operation — it runs silently and exits when done.

---

### Open Specific Manual from Command Line (by Chapter Number)

```sh
ManualViewer.exe --lang eng --bookid 4 --chapter 9
```

- Opens the viewer directly to the specified manual, language, and chapter.
- The chapter panel highlights the active chapter after jumping.
- Works in both Single Page and Continuous view modes.
- **Single-instance:** If ManualViewer is already running, the existing window will be brought to focus and jump to the specified location instead of opening a second instance.

---

### Open Specific Manual from Command Line (by Index / Topic)

```sh
ManualViewer.exe --lang eng --bookid 4 --index 55
```

- Opens the viewer directly to the manual entry at index 55.
- Useful for launching from external tools or automation scripts that reference specific topic indices.

---

### Open Specific Manual Topics Page from Command Line
```sh
ManualViewer.exe --lang eng --bookid 4 --jp 33
```
* Opens directly to the specified manual jump to the exact page.
* It jumps to the bookid's specific page having 33 page no. and topic associated with it.

---

### Open Specific Manual Topics Keys from Command Line
```sh
ManualViewer.exe -l cht -b 4 --key "13-4-3" 
ManualViewer.exe -l cht -b 4 -c 13 --key "13-4-3" 
```
* Opens directly to the specified manual and search all titles for "13-4-3".
* It jumps to the bookid's  specific and then search only chapter 13 titles.

---

### Free Access Mode (Default Launch)

```sh
ManualViewer.exe
```

- Loads the default `manuals.json` from the same directory as the executable.
- Displays the full GUI with all manuals available for browsing.

---

### Load Custom Manual JSON via Command Line

```sh
ManualViewer.exe -j "custom_manuals.json"
```

or equivalently:

```sh
ManualViewer.exe --json "custom_manuals.json"
```

> ⚠️ **Important:** The old `--manualinfo` flag has been **replaced** by `-j` / `--json`. Please update any scripts or shortcuts that used the old flag.

- Loads the viewer using a custom JSON manifest instead of the default `manuals.json`.
- The custom JSON must follow the same schema as a standard `manuals.json`.

---

### Custom JSON Schema Reference

```json
{
    "relative_path": "./manuals/",
    "manual_list": [
        {
            "bookid": 1,
            "language": "eng",
            "manual_name": "M PLC CPU Unit User Manual",
            "path": "eng/01_M_PLC_CPU_Unit_User_Manual_en.pdf",
            "chapters": [
                "Chapter 1 Overview",
                "Chapter 2 Product Lineup",
                "Chapter 3 System Configuration"
            ]
        }
    ]
}
```

---

## 🌙 Dark Mode Note

ManualViewer supports system-level Dark Mode. All toolbar buttons and controls are designed to remain clearly visible in both light and dark themes. If you experience display issues after a system theme change, restarting the application will restore correct rendering.

---

## 📞 Support

For additional assistance:
- **Email:** newmail@xyz.com
- **Contact:** XXXXX XXXXX

---

### Version 1.0 [OLD Version]
- Initial release
- Qt6 PDF rendering
- Chapter navigation
- Multi-language support (English / Chinese)
- Text search
- Page navigation buttons
- Zoom controls
- Command line parsing and launching
- Deployment via `deploy.bat`