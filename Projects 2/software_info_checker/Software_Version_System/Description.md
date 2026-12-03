# 🖥️ Software Version Management System
A complete solution for managing software version updates across distributed applications. This system allows client applications to check for updates and provides administrators with tools to manage version information securely.

## 🏗️ System Architecture
```sh
        ┌─────────────────┐    ENCRYPTED JSON over HTTP    ┌──────────────────┐
        │   Qt Client     │ ←───────────────────────────→  │  Node.js Server  │
        │  (C++/Qt App)   │                                │   [Cloud Hosted] │
        └─────────────────┘                                └──────────────────┘
            ↑                                                   ↑
            │                                           JSON Config Management
            │                                                   │
            │                                           ┌───────────────────┐
            └───────────────────────────────────────────│  Admin Tool       │
                    (Version Checks)                    │ (GUI + Standalone)│
                                                        └───────────────────┘
```
## 🆕 What's New - Major Updates
#### 🔒 Encrypted Communication
- **Client-Server**: All data transmission is now encrypted
- **Secure Protocol**: Plain JSON queries converted to encrypted format

#### 🎯 Enhanced Admin Tool
- **Table-Based Editor**: Direct JSON editing in tabular format
- **Standalone Executable**: No Python required for end-users
- **Streamlined Workflow**: Download → Edit in Table → Upload

#### 🚀 Production Deployment
- **Docker Optimized**: Port changed from local to remote for production
- **Standalone Clients**: Both Qt and Admin tools as executable files

#### 🏗️ Modular Build System
- **Separate Library/App**: Clean separation between core functionality and GUI
- **Shared Binaries**: All executables and libraries in /bin folder
- **Independent Builds**: Can build components separately

## 📦 Project Components
#### 1. **Qt Client Application (/src)**
**Purpose**: End-user application that checks for software updates
- **Features:**
    - Graphical user interface built with Qt 5.15.2
    - **Modular Architecture**: Separated into library (/src/library) and application (/src/app)
    - All server queries/responses are encrypted
    - Version checking functionality via UTIL::VersionChecker class
    - Asynchronous server communication
    - User-friendly result display
    - **Static Library**: libVersionCheckerLib.a for code reuse
    - **Production Ready**: Deployable standalone executable

- **Key Files:**
    - **mainwindow.cpp/h** - Main application window
    - **versionchecker.cpp/h** -  Core version checking library with encryption
    - **main.cpp** - Application entry point

- **Example Query:**
```json
    // Original Query (encrypted internally):
    {"ID":"Uperlogic", "CMD":"VERSION", "major":1, "minor":0, "patch":0}

    // Transmitted (encrypted):
    {"ID":"Uperlogic", "COMMAND":"7f3a1b4c8d..."}
```   

- **Usage:**
    - 1. Enter product name (e.g., "Uperlogic")
    - 2. Set current version using major.minor.patch spin boxes
    - 3. Click "Check" to query server
    - 4. View results: Up-to-date, New version available, or Error

- **Example Query:**
```json
    {
        "cmd": "VERSION",
        "ID": "Uperlogic",
        "major": 1,
        "minor": 2,
        "patch": 0
    }
```

#### 2. **Node.js Server (/server)**
**Purpose**: Central server that manages version information and handles client queries
- **Features:**
    - RESTful API for version checks and admin operations
    - JSON-based data storage
    - Docker containerization for easy deployment
    - CORS enabled for cross-origin requests
    - **Encryption Support**: Decrypts incoming requests and encrypts responses
    - **Production Port**: Now runs on port 3333


- **API Endpoints:**
    - **POST /version** - Client version checks
    - **GET /admin/download** - Download current configuration
    - **POST /admin/upload** - Upload new configuration
    - **GET /status** - Server health check

- **Configuration File (version-data.json):**
```json
    {
        "version_info": [
            {
            "product": "Uperlogic",
            "latest_version": {
                "major": 1,
                "minor": 3,
                "patch": 4
            },
            "link": "http://fatke.com/uperlogic_sign_installer.exe"
            }
        ]
    }
```
- **Deployment:**
```sh
    #run on system locally
    cd server
    npm install
    npm start
    # Or with Docker:
    docker build -t version-server .
    docker-compose up -d
```

#### 3. **Python Admin Tool (/admin-tool)**
**Purpose**: Advanced administrative tool with GUI table editor and standalone executable
- **Features:**
    - **Table-Based Editor**: Direct editing of version data in spreadsheet format
    - **Dual interface**: Command-line and GUI
    - Secure encryption/decryption of configuration files
    - **Standalone Executable**: VersionManagerAdmin.exe - no Python required
    - Data validation before upload
    - **Live Server Integration**: Pre-configured for production server

- **🆕 Table Editor Features:**
    - Add/Edit/Delete products directly in table
    - Version Spinners for easy version number input
    - Real-time Validation of data format
    - No JSON Knowledge Required for administrators

- **Command-line Usage:**
```sh
    # Download current config as = config.json
    python version_manager.py --cmd download --output config.json

    # Download with encryption
    python version_manager.py --cmd download --output config.enc --encrypt --key mypassword

    # Upload new config as = new_config.json
    python version_manager.py --cmd upload --file new_config.json

    # Test server connection
    python version_manager.py --cmd test
```
- **GUI Usage:**
```sh
    cd admin-tool
    build.bat
    # check the root bin folder for the exe.
    # Output: /bin/VersionManagerAdmin.exe
```

## 🚀 Quick Start Guide
#### Prerequisites
- Qt 5.15.2 with MinGW compiler (for client development)
- Node.js 18+ and npm (for server development)
- Python 3.8+ (for admin tool development only)
- Docker (optional, for server deployment)

#### **Step 1: Start the Server**
```sh
    # Server is already live at port
    # http://xxxxxxxxxxxxxxxxx
    # Or run locally:  
    cd server
    npm install
    npm start
```

#### **Step 2: Build and Run Qt Client**
```sh
    mkdir build && cd build
    cmake ..
    cmake --build .
    # Run executable [Project root]
    ./bin/SoftwareVersionSystem.exe
```

#### **Step 3: Manage Version Data (Admin)**
```sh
    # Option 1: Run standalone executable (no Python needed)  [Project root]
    ./bin/VersionManagerAdmin.exe

    # Option 2: Run from source (development)
    cd admin-tool
    pip install -r requirements.txt
    python version_manager_gui.py
```

## 🔧 Development Details
#### Build System
- **Client:** CMake with Qt5  (Library + Application)
- **Server:** Node.js with Express  + Encryption Middleware
- **Admin Tool:** Python with Tkinter GUI + PyInstaller for standalone EXE
 
#### Data Flow
- 1. Client Query: Qt app sends version check request to server
- 2. Server Processing:  Decrypts request, compares versions, encrypts response
- 3. Response: Returns encrypted status and download link
- 4. Admin Management: Table-based editing with automatic JSON conversion

#### Security Features
- XOR Encryption: All client-server communication encrypted
- Production Hardening: Live server with proper firewall settings
- Standalone Executables: No runtime dependencies for end users
- Data Validation: Server-side validation of all incoming data

## 🧪 Testing [Local system]
#### Test Client-Server Communication
- 1. Start the Node.js server
- 2. Run Qt client application
- 3. Enter product: "Uperlogic", version: 1.0.0
- 4. Expected: "New Version Available: 1.3.4"

#### Test Admin Operations
- 1. Use admin tool to  "Download & Edit" - opens table with current data
- 2. Add new product: "TestApp" version 2.0.0
- 3. Edit existing product version numbers
- 4. Click "Save Changes" then "Upload Changes"
- 5. Verify changes with client application

#### 🔒 Security Notes
- **🆕 Enhanced Security**
    - Encrypted Transmission: All data between client and server is encrypted
    - Production Environment: Server deployed with proper security measures
    - No Plain Text: Version queries and responses are never sent in clear text
    - Standalone Deployment: Admin tool executable has no external dependencies

- **Best Practices**
    - Change encryption keys for production use
    - Use HTTPS for production server (recommended)
    - Regular server updates and security patches
    - Monitor server logs for unusual activity

## 🐛 Troubleshooting
#### Client cannot connect to server:
- Check that both client and server use same encryption key
- Verify server is running on correct port
- Check firewall settings
- Ensure correct server URL in client

#### Admin tool upload fails:
- Verify user has appropriate permissions
- Check encryption settings match server configuration
- Ensure server is accessible at configured URL

#### Standalone Executable Issues:
- Ensure all required DLLs are included in build
- Test on clean Windows machine without Python
- Check Windows version compatibility (Windows 10/11)

#### Docker issues:
- Ensure Docker daemon is running
- Check port 3000 is not occupied
- Verify Dockerfile build context

## 📁 Project Structure
```sh
    software_version_system/
    ├── bin/                                # 🆕 ALL BINARIES AND EXE HERE
    ├── src/                           # Source Code
    │   ├── library/                        # 🆕 Version Checker Library
    │   └── app/                            # 🆕 Qt Application
    ├── server/                        # Node.js Server
    ├── admin-tool/                    # Python Admin Tool
    └── deploy.bat                          # 🆕 Deployment scripts
```
