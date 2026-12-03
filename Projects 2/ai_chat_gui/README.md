# AI Chat GUI 🖥️

A modular, reusable AI Chat application built with **Qt 5.6 (MinGW 32-bit)**.
The project is split into a reusable static library (`AiChatLib`) and a lightweight GUI application (`AI_chat_Uperlogic`) that consumes it.

---

## 📂 Project Structure

The repository is organized into three main areas: the library, the application, and the build output.

```text
C:\Qt_Work\ai_chat_gui\
│
├── ai_chat_gui.pro               # Top-level Qt project (builds both)
│
├── AiChatLib\                    # 🧠 The Core Library
│   ├── AiChatLib.pro             # Library project file
│   ├── aichatlib_global.h        # Export macros
│   ├── appsettings.h/.cpp        # Manages config.ini (tokens, URL, theme)
│   ├── chatapiclient.h/.cpp      # Network layer (handles FastGPT API)
│   ├── chattypes.h               # Shared structs and enums
│   ├── chatbubblerenderer.h/.cpp # Builds the HTML for chat bubbles
│   ├── chatwidget.h/.cpp         # The entire Chat UI
│   ├── settingsdialog.h/.cpp     # Developer-only settings UI
│   └── aichatfactory.h/.cpp      # Helper factory for easy widget creation
│
├── AI_chat_Uperlogic\            # 🖥️ The GUI Application
│   ├── AI_chat_Uperlogic.pro     # App project file (links AiChatLib)
│   └── main.cpp                  # entry point 
│
├── lib\                          # 📦 Output folder for the compiled library
│   └── libAiChatLib.a            # Generated static library
│
└── bin\                          # 🚀 Output folder for the final executable
    ├── AI_chat_Uperlogic.exe     # The final application
    ├── config.ini                # User/Dev settings (auto-generated)
    └── [Qt DLLs, OpenSSL DLLs]   # Deployment dependencies
```

---

## ✨ Features

- **Modern Chat UI:** Styled chat bubbles (AI on the left, User on the right).
- **Light & Dark Modes:** Toggle between themes instantly. All bubbles and text adapt.
- **Transient Toasts:** System notifications (like "Settings saved") appear briefly and fade out without cluttering the chat history.
- **Server Status Monitoring:** A background timer pings the server. The top-right label shows: 🟡 Connecting, 🟢 Online, or 🔴 Offline.
- **Offline Handling:** If the server goes down, the input field is disabled to prevent errors.
- **Keyboard Shortcuts:**
  - `Enter` to send.
  - `Shift + Enter` for a new line.
- **Interactive Nodes:** Automatically renders Dropdowns or Form dialogs if the AI workflow requires user input (e.g., FastGPT interactive nodes).
- **Reusable Design:** The entire UI is wrapped inside `ChatWidget`. You can embed this widget inside Uperlogic (or any other Qt app) easily.

---

## 🛠️ Build Instructions

### Prerequisites

- Qt 5.6.0 (MinGW 32-bit)

### Step-by-Step Build

1. Open **Qt Creator**.
2. Open the top-level project file: `C:\Qt_Work\ai_chat_gui\ai_chat_gui.pro`.
3. Right-click the project root in the sidebar and select **Run qmake**.
4. Click **Build → Clean All**.
5. Click **Build → Rebuild All**.

### What happens during the build?

1. `AiChatLib` compiles first and generates `lib/libAiChatLib.a`.
2. `AI_chat_Uperlogic` compiles next, links against the `.a` file, and outputs `bin/AI_chat_Uperlogic.exe`.
3. `windeployqt` automatically runs to copy all necessary Qt DLLs and OpenSSL files into the `bin/` folder.

---

## 📖 How the Application Works

### Sending a Message

1. Type your message into the text box at the bottom.
2. The **Send** button will turn Green.
3. Press `Enter` (or click **Send**). The message will appear on the left.
4. The AI will display a ⏳ *Thinking...* bubble, which will be replaced by the final answer on the right.

### Managing Conversations

- **New Chat:** Clears the screen and starts a fresh context with the AI.
- **Clear:** Clears the current screen (asks for confirmation first).
- **Theme Toggle:** Switches between Light and Dark mode.

### Where are my settings saved?

The application saves your preferences (Theme) and the API configuration in a file named `config.ini`.
By default, this file is saved in the same folder as the executable (`bin/config.ini`).

> **Note for Enterprise deployment:** The config file location can be moved to `%APPDATA%\Uperlogic\AiChat.ini` via the Developer Settings.

---

## 🕵️ Developer Mode

The end-user should not see API keys or server URLs. By default, the **Settings (⚙️)** button is hidden.

To reveal the Settings button, a developer can use one of three methods:

1. **Keyboard Shortcut (In-App):** Press `Ctrl + Shift + Alt + S` while the app is running.
2. **CLI Argument:** Launch the app via command prompt:
   ```bat
   AI_chat_Uperlogic.exe --dev
   ```
3. **Environment Variable:** Set the variable in the command prompt, then launch the app:
   ```bat
   set AICHAT_DEV=1
   ```

### The Settings Dialog

Once unlocked, click the **⚙️ Settings** button to access:

| Setting | Description |
|---|---|
| **API Key** | The FastGPT Bearer token. |
| **App ID** | The FastGPT application ID. |
| **API URL** | The endpoint (e.g., `https://cloud.fastgpt.io/api/v2/chat/completions`). |
| **Status Poll** | How often to check if the server is online. |
| **Config Location** | Choose between "Next to executable" (Portable) or `%APPDATA%` (Standard Windows). |
| **Dark Theme** | Toggle the UI theme. |

Press `Ctrl + Shift + Alt + S` again to hide the Settings button when you are done.

---

## 👨‍💻 Integrating AiChatLib into Other Apps (e.g., Uperlogic)

Because the UI is completely decoupled from the app, you can embed the chat into any existing Qt window.

```cpp
#include "aichatfactory.h"
#include "appsettings.h"

// 1. Create the widget (parent it to your layout/window)
QWidget *chatWidget = AiChat::CreateChatAIWidget(this);

// 2. (Optional) If you want to share your app's settings:
AiChat::AppSettings *settings = new AiChat::AppSettings(this);
settings->setApiUrl("https://your-custom-endpoint.com");
QWidget *customChat = AiChat::CreateChatAIWidget(this, settings);

// 3. Add it to your layout
ui->mainLayout->addWidget(chatWidget);
```

---

## ⚠️ Troubleshooting

### 1. App says "Invalid response from server"

The server may be down, or the FastGPT model is disabled. Check the **Application Output** console in Qt Creator for the exact JSON error returned by FastGPT.

### 2. SSL Errors (`cannot resolve SSLv2_client_method`)

Harmless warnings in Qt 5.6. Ensure `libeay32.dll` and `ssleay32.dll` are in the same folder as the `.exe` (the build script does this automatically).

### 3. Button is greyed out

If the status indicator says 🔴 Offline, the input field is locked. Check your internet connection or verify the API URL.


---
## Build History
- Last Updated : 28/10/2026
- Version : 1.0.0