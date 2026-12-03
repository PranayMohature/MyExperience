const express = require('express');
const cors = require('cors');
const bodyParser = require('body-parser');
const fs = require('fs');
const path = require('path');
const EncryptionUtil = require('./encryption-util');

const app = express();
const PORT = process.env.PORT || 3333;
const DATA_FILE = path.join(__dirname, 'version-data.json');
const encryptionUtil = new EncryptionUtil();

app.use(cors());
app.use(bodyParser.json());
app.use(bodyParser.urlencoded({ extended: true }));

// function to read version data
function readVersionData() {
    try {
        const data = fs.readFileSync(DATA_FILE, 'utf8');
        return JSON.parse(data);
    } catch (error) {
        console.error('Error reading version data:', error);
        return { version_info: [] };
    }
}

// function to write version data
function writeVersionData(data) {
    try {
        fs.writeFileSync(DATA_FILE, JSON.stringify(data, null, 2));
        return true;
    } catch (error) {
        console.error('Error writing version data:', error);
        return false;
    }
}

// function to compare versions
function isNewerVersion(clientMajor, clientMinor, clientPatch, serverMajor, serverMinor, serverPatch) {
    if (serverMajor > clientMajor) return true;
    if (serverMajor === clientMajor && serverMinor > clientMinor) return true;
    if (serverMajor === clientMajor && serverMinor === clientMinor && serverPatch > clientPatch) return true;
    return false;
}

// API Endpoint: Version Check (for client applications)
app.post('/version', (req, res) => {
    console.log('Received encrypted request', req.body);
    
    const { ID, COMMAND } = req.body;
    
    if (!ID || !COMMAND || typeof COMMAND !== 'string') {
        return res.status(400).json({
            status: 0,
            error: "Invalid encrypted request format"
        });
    }
    
    let decryptedData;
    try {
        decryptedData = encryptionUtil.decryptVersionRequest(COMMAND);
        console.log('Decrypting request data:{ID:.....}');
    } catch (error) {
        console.error('Decryption error:', error);
        return res.status(400).json({
            status: 0,
            error: "Invalid or corrupted encrypted data"
        });
    }
    
    const { cmd, major, minor, patch } = decryptedData;
    
    if (cmd !== 'VERSION' || !ID || major === undefined || minor === undefined || patch === undefined) {
        return res.status(400).json({
            status: 0,
            error: "Invalid decrypted request format"
        });
    }
    
    const versionData = readVersionData();
    
    // Support both product name and product_id lookup
    let productInfo;
    if (isNaN(ID)) {
        // ID is product name
        productInfo = versionData.version_info.find(item => item.product === ID);
    } else {
        // ID is product_id
        const productId = parseInt(ID);
        productInfo = versionData.version_info.find(item => item.product_id === productId);
    }
    
    if (!productInfo) {
        const errorResponse = {
            status: 0,
            error: "Product not found"
        };
        const encryptedResponse = encryptionUtil.encryptVersionResponse(errorResponse);
        
        return res.json({
            ID: ID,
            RESPONSE: encryptedResponse
        });
    }
    
    const serverVersion = productInfo.latest_version;
    
    let response;
    if (isNewerVersion(major, minor, patch, serverVersion.major, serverVersion.minor, serverVersion.patch)) {
        response = {
            status: 2,
            link: productInfo.link,
            new_version: `${serverVersion.major}.${serverVersion.minor}.${serverVersion.patch}`
        };
        console.log('Sending update response to client.');
    } else {
        response = {
            status: 1
        };
        console.log('Client is up-to-date.');
    }
    
    const encryptedResponse = encryptionUtil.encryptVersionResponse(response);
    
    res.json({
        ID: ID,
        RESPONSE: encryptedResponse
    });
});

// API Endpoint: Download current configuration
app.get('/admin/download', (req, res) => {
    console.log('Admin download request received');
    
    const versionData = readVersionData();
    res.json({
        success: true,
        data: versionData
    });
});

// API Endpoint: Encrypted admin download
app.get('/admin/download-encrypted', (req, res) => {
    console.log('Encrypted admin download request received');
    try {
        const versionData = readVersionData();
        
        // Encrypt the response data
        const encryptedData = encryptionUtil.encryptData({
            cmd: 'ADMIN_DOWNLOAD',
            data: versionData,
            timestamp: Math.floor(Date.now() / 1000)
        });
        
        res.json({
            success: true,
            data: encryptedData
        });
    } catch (error) {
        console.error('Encryption error:', error);
        res.status(500).json({
            success: false,
            error: "Encryption failed"
        });
    }
});

// API Endpoint: Upload new configuration
app.post('/admin/upload', (req, res) => {
    console.log('Admin upload request received');
    
    const { data } = req.body;
    
    if (!data || !data.version_info) {
        return res.status(400).json({
            success: false,
            error: "Invalid data format"
        });
    }
    
    if (writeVersionData(data)) {
        res.json({
            success: true,
            message: "Version data updated successfully"
        });
    } else {
        res.status(500).json({
            success: false,
            error: "Failed to update version data"
        });
    }
});

// API Endpoint: Encrypted admin upload
app.post('/admin/upload-encrypted', (req, res) => {
    console.log('Encrypted admin upload request received');
    console.log('Received encrypted request', req.body);

    const { data } = req.body;
    
    if (!data || typeof data !== 'string') {
        return res.status(400).json({
            success: false,
            error: "Invalid encrypted data format"
        });
    }
    
    let decryptedData;
    try {
        decryptedData = encryptionUtil.decryptData(data);
        
        if (decryptedData.cmd !== 'ADMIN_UPLOAD' || !decryptedData.data) {
            return res.status(400).json({
                success: false,
                error: "Invalid encrypted request format"
            });
        }
        
        if (writeVersionData(decryptedData.data)) {
            res.json({
                success: true,
                message: "Version data updated successfully"
            });
        } else {
            res.status(500).json({
                success: false,
                error: "Failed to update version data"
            });
        }
    } catch (error) {
        console.error('Decryption error:', error);
        res.status(400).json({
            success: false,
            error: "Decryption failed: " + error.message
        });
    }
});

// API Endpoint: Get server status
app.get('/status', (req, res) => {
    res.json({
        status: 'Server is running',
        timestamp: new Date().toISOString(),
        port: PORT
    });
});

app.listen(PORT, () => {
    console.log(`Version Check Server running on port: ${PORT}`);
    console.log(`Version data file: ${DATA_FILE}`);
    console.log(`Available endpoints:`);
    console.log(`  POST /version              - Client version check (ENCRYPTED)`);
    console.log(`  GET  /admin/download       - Admin download config (Regular)`);
    console.log(`  POST /admin/upload         - Admin upload config (Regular)`);
    console.log(`  GET  /admin/download-encrypted - Admin download (ENCRYPTED)`);
    console.log(`  POST /admin/upload-encrypted   - Admin upload (ENCRYPTED)`);
    console.log(`  GET  /status               - Server status`);
});

process.on('SIGINT', () => {
    console.log('\nShutting down server ...');
    process.exit(0);
});