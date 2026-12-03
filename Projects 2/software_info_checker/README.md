# Software Version Query



## Main Goal

### 1. Create a node.js server
    a. support client querying wether exsiting new software version.
    b. retrieve new download link when there is newer version.
### 2. Create a library that support querying software
### 3. A manage client for supporting manage the server datas.
    a. easier for client list current server configuration.
    b. support manage server software information. (Add product version, download link info...etc)

## Deveplop Enviornment

* Using node.js in docker for easier deploy into the cloud server.
* Manage Client can be written in python, c++  the easier deploy the better
* For Library using Qt or pure c++ code for integration into our existing application.

## Ideas

* For easier expanding the datas. Considering using a json format to maintain software information.

```json
{
    "verson_info":[
        {
            "product":"Uperlogic",
            "latest_version":[
                "major":1,
                "minor":2,
                "patch":0
            ],
            "link":"http://fatke.com/uperlogic_sign_installer.exe"
        },
        {
            "product":"FvDesigner",
            "latest_version":[
                "major":6,
                "minor":0,
                "patch":0
            ],
            "link":"http://fatke.com/uperlogic_sign_installer.exe"
        }
    ]
}
```
---

### C++ Client querying software api prototype.
```C++
    namespace UTIL{

        struct QueryResult
        {
            enum RESPONSE
            {
                RES_ERROR,
                RES_NO_NEW_VERSION,
                RES_NEW_VERSION_FOUND
            };

            RESPONSE res_{RES_ERROR};
            std::string download_link_;
            int major_{0};
            int minor_{0};
            int patch_{0};
        };

        QueryResult NewVersionCheck(std::string const& Product, int curMajor, int curMinor, int curPatch);
    }
```
* Consider Sending a small json string to the server as query string
    ```json
    {
        "cmd":"VERSION",
        "ID":"Uperlogic",
        "major":1,
        "minor":2,
        "patch":0
    }
    ```

* Server reply a json string as well
    ```json
    {
        /// can mapp to the enum  RESPONSE              
        //  RES_ERROR =0,
        //  RES_NO_NEW_VERSION=1,
        //  RES_NEW_VERSION_FOUND=2
        "status": 0,
        "link": "http://fatke.com/uperlogic_sign_installer.exe",
        "new_version": "1.3.4"
    }
    ```
* The C++ api is responsible for wrapping all the communication process and json data sending reciving process.

---

### The Manage Client is mainly focusing on retrieving, modifying the json file above.
*   Support Retrieve Current JSON file.
*   Support Updating JSON file.

*   **[Advanced]** For Security Reason, The data should be encrypt with a private key for download and upload.

    Command Example:
    ```sh
    # downloading current json config to local
    version_man.exe --key mykey --cmd download --ouput some/where/jsonfile

    # uploading json config to server
    version_man.exe --key mykey --cmd upload --file some/where/newjson
    ```
