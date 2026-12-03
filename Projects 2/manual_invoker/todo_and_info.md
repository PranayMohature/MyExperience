# Task

## Feature

- [x] Build In Qt6
- [x] Rendering PDF
- [x] Analyze PDFs to json with chapter info & book id
- [x] Support Command line handling the .exe
- [x] Search Text
- [x] Page Navigation (Buttons & Logic)
- [x] Display the Loaded book name list in the upper menu
- [x] Deploy exe
- [x] PDF Text Selection & support copy
- [x] Continuous mode and Single page mode view
- [x] Page selector (jump to specific page via input)
- [x] PDF rendering in continuous mode
- [x] Search result improved (accuracy and relevance)
- [x] Highlight text of search results in both view modes (continuous & single page)
- [x] Command line argument handling (corrected parsing and routing)
- [x] Loading the correct manual based on command line arguments
- [x] Search results cleared when loading a new PDF
- [x] Chapter GUI follows and highlights based on the current page
- [x] Fixed: Search results not displaying correctly
- [x] Fixed: Some buttons not displaying clearly in Dark Mode
- [x] Fixed: Scale change when switching view mode causing display problem
- [x] Fixed: Chapter jump behavior re-checked and corrected
- [x] Fixed: Some PDF manual parsing resulting in 0 chapters
- [x] Remember ManualViewer's layout and position on close (restored on next launch)
- [x] When changing language combo-box, directly load the same book for the new language
- [x] Added extra tool button to re-show the Chapter GUI after it is closed
- [x] When using command to invoke ManualViewer, keep only one instance running
- [x] After jumping via command, Chapter Highlight follows the jumped location
- [x] Fixed: Jumping not working in continuous view mode
- [x] Make PDF links clickable and jump to the corresponding chapter/page
- [x] Changed command line parsing for custom manual JSON: from `--manualinfo` to `-j` / `--json` flag (`ManualViewer.exe -j "file.json"`)
- [x] Added option to choose a custom JSON file via the GUI menu (runtime loading)


## Completed Work

- Deployment for project created using a `deploy.bat` file in project.
- PDF text selection and copy support implemented.
- Continuous and single page rendering modes added.
- Persistent window layout (position & size) saving on close.
- Language-aware book switching in combo-box.
- Single-instance enforcement when launched via command line.
- Clickable internal PDF links with chapter-aware jump.
- Custom JSON loading both via CLI and via GUI menu at runtime.


## Remaining Work

- _(No pending items at this time — all tracked features and fixes are complete.)_


---

# Steps for Deployment

### 📌 Step 1: Build the Project in Qt Creator
```sh
    * Open Qt Creator → Load your ManualViewer project CMakelists.txt.
    * Clean & Rebuild:
        - Click Build → Clean All
        - Click Build → Rebuild Project (Ctrl+Shift+B)
    * Verify Build Output:
        - Check bin/ folder in project directory.
```

### 📌 Step 2: Run the deploy.bat file in the folder.
```sh
    * Double-click deploy.bat
    * Deploy folder will be created with all the dependency of the project for standalone exe.
    * Navigate to deployed/ folder.
    * Double-click ManualViewer.exe
```


#### Says we have a manual folder like following
```tree
├─ 📂manuals
│  ├─ 📂cht
│  │      01_M_PLC_CPU_Unit_User_Manual_cht_20250311.pdf
│  │      02_M_PLC_Expansion_Module_Specification_Manual_cht_20241220.pdf
│  │      03_M_PLC_Function_and_Application_User_Manual.pdf
│  │      04_M_PLC_Software_User_Manual.pdf
│  │      05_M_PLC_Structured_Language_ST_Manual_cht.pdf
│  │      06_M_PLC_Motion_User_Manual_cht.pdf
│  │      07_M_PLC_Instruction_User_Manual.pdf
│  │      08_M_PLC_Binary_Communication_Protocol_User_Manual_cht.pdf
│  │      09_M_PLC_Function_Function_Block_User_Manual_cht.pdf
│  │
│  └─ 📂eng
│          01_M_PLC_CPU_Unit_User_Manual_en_20250311-1.pdf
│          02_M_PLC_Expansion_Module_Specification_Manual_en_20241220.pdf
│          03_M_PLC_Function_and_Application_User_Manual.pdf
│          04_M_PLC_Software_User_Manual.pdf
│          05_M_PLC_Structured_Language_ST_Manual_en.pdf
│          06_M_PLC_Motion_User_Manual_en.pdf
│          07_M_PLC_Instruction_User_Manual.pdf
│          08_M_PLC_Binary_Communication_Protocol_User_Manual_en.pdf
│          09_M_PLC_Function_Function_Block_User_Manual_eng.pdf
├─ 🔢 ManualViewer.exe
```

---

### There should be 4 modes for the ManualViewer.exe

#### 1. Parsing Folder PDFs & Generate JSON
* **No need to display GUI. Only generate manuals.json**

## ➡️ Description
* This mode analyzes PDF files in a specified folder and generates a JSON index file.
* It uses the **sources.json** file in the project folder which has the names and paths of the manuals.
* From `sources.json` the `manuals.json` is generated.

```json
[
    {
        "name": "CPU Unit User Manual (Chinese)",
        "path": "manuals/cht/01_M_PLC_CPU_Unit_User_Manual_cht_20250311.pdf"
    },
    {
        "name": "Expansion Module Specification (Chinese)",
        "path": "manuals/cht/02_M_PLC_Expansion_Module_Specification_Manual_cht_20241220.pdf"
    },
    {
        "name": "Function and Application User Manual (Chinese)",
        "path": "manuals/cht/03_M_PLC_Function_and_Application_User_Manual.pdf"
    },
    ...
    {
        "name": "PLC Instruction User Manual (English)",
        "path": "manuals/eng/07_M_PLC_Instruction_User_Manual.pdf"
    },
    {
        "name": "Binary Communication Protocol User Manual (English)",
        "path": "manuals/eng/08_M_PLC_Binary_Communication_Protocol_User_Manual_eng.pdf"
    },
    {
        "name": "Function Function Block User Manual (English)",
        "path": "manuals/eng/09_M_PLC_Function_Function_Block_User_Manual_eng.pdf"
    }
]
```

## ➡️ Command
```sh
./ManualViewer.exe --parse [PDF_FOLDER_PATH] --output [OUTPUT_JSON_PATH]
```

## ➡️ Example
```sh
./ManualViewer.exe --parse ./manuals/ --output ./manuals.json
```

## ➡️ Steps
    - Run the command above
    - The application will:
        - Scan all PDFs in the specified folder
        - Extract chapter information from each PDF
        - Generate a JSON file with the manual structure
        - Check the generated JSON file for accuracy

* The `manuals.json` may look like the following:
```json
{
    "relative_path": "./manuals/",
    "manual_list": [
    {
        "bookid": 1,
        "chapters": [
            "目錄",
            "前言",
            "第1章 總覽",
            "第2章 產品陣容",
            "第3章 系統配置",
            "第4章 UperLogic",
            "第5章 CPU模組介面和週邊功能",
            "第6章 M系列PLC規格",
            "第7章 電源供應器配線&功率消耗計算及電源時序要求",
            "第8章 終端模組",
            "第9章 快速上手",
            "第10章 硬體安裝與接線",
            "第11章 維護與檢查"
        ],
        "language": "cht",
        "manual_name": "M PLC CPU Unit User Manual",
        "path": "cht/01_M_PLC_CPU_Unit_User_Manual_cht_20250311.pdf"
    },
    {
        "bookid": 2,
        "chapters": [
            "目錄",
            "使用本產品注意事項",
            "免責聲明",
            "第1章 擴充模組一覽表",
            "第2章 M系列PLC之擴充",
            "第3章 安裝與接線",
            "第4章 電源配線&功率消耗計算及電源時序要求",
            "第5章 數位輸入電路",
            "第6章 數位輸出電路",
            "第7章 進階及電源擴充模組規格",
            "第8章  Plug-in 擴充板規格",
            "第9章 高速模組規格",
            "第10章 本地I/O擴充模組規格",
            "第11章 周邊與附件",
            "第12章  Plug-in 擴充板應用設定",
            "第13章 擴充模組應用設定",
            "第14章 進階及電源擴充外型尺寸圖",
            "第15章 高速擴充外型尺寸圖",
            "第16章 本地I/O擴充模組外型尺寸圖",
            "第17章 周邊與附件外型尺寸圖",
            "第18章 檢修和保養",
            "修訂紀錄"
        ],
        "language": "cht",
        "manual_name": "M PLC Expansion Module Specification Manual",
        "path": "cht/02_M_PLC_Expansion_Module_Specification_Manual_cht_20241220.pdf"
    }
    ]
}
```

---

#### 2. Directly execute ManualViewer.exe (Free Access Mode)

## ➡️ Description
* Load the default (e.g. `manuals.json`) previously generated.
* (No need to analyze PDF — just display)

## ➡️ Command
```sh
./ManualViewer.exe
```

## ➡️ Steps
    - Ensure you have previously generated a manuals.json file (using Mode 1)
    - Check manuals.json is in the same directory as the executable
    - Simply run the executable without arguments
    - The GUI will load showing all available manuals

---

#### 3. Pop up Manual (Directly Jump to Specific Location)

## ➡️ Description
* Loads `manuals.json` as in direct execution mode.
* Displays the given language, book, and chapter.
* This mode opens the viewer directly to a specific chapter.
* If ManualViewer is already running, the existing instance will be brought to focus and jump to the specified location (single-instance enforcement).

## ➡️ Command
```sh
./ManualViewer.exe --lang [LANGUAGE] --bookid [BookId] --chapter [CHAPTER_NUMBER]
```

## ➡️ Example
```sh
./ManualViewer.exe --lang eng --bookid 4 --chapter 9
```

## ➡️ Steps
    - Run the command.
        - Opens directly to the specified manual.
        - Command jumps directly to Chapter 9.
        - Chapter panel highlights the active chapter after jump.
        - Works correctly in both Single Page and Continuous view modes.

---

#### 4. Direct Open Custom JSON Load

## ➡️ Description
* Loads the manuals structure according to a custom JSON file path.
* Can be invoked both from the command line and from within the GUI menu at runtime.

## ➡️ Command (CLI)
```sh
./ManualViewer.exe -j "custom_manuals.json"
```
or
```sh
./ManualViewer.exe --json "custom_manuals.json"
```

> ⚠️ **Note:** The old `--manualinfo` flag has been replaced by `-j` / `--json`.

## ➡️ GUI (Runtime)
* Go to **File → Load Custom Manual JSON** in the menu bar.
* A file picker dialog will open — select your custom `.json` file.
* The manual list will reload automatically from the selected file.