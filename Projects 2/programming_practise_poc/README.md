# Qt QWidget Practice Repository

This repository contains my programming practice with **QWidget** and **Qt**, using both **CMake** and **QMake** as build systems. I will be pushing various proof-of-concept (PoC) projects here as I explore and refine my Qt development skills.

## Build Dependencies

- **Qt 5.6** 
- **MinGW 4.9.2** 
- **CMake**
- **QMake** 

# Steps to run tasks

## For Task1 - TeamMembers

- Build and run
- Add or remove the user according to need and then export.
- The file get saved in the C directory.

## For Task2 - DLL

**Employeedata**

    - Open Employeedata project in Qt Creator.
    - Before building set the build directory to C:\
    - Goto Build and build Project.
    - Your Dll file will be created and thats it.

**ManageDll**

    - Open ManageDll project in Qt Creator.
    - Build and run Project.
    - Try Adding, removing, import&export json.
    - The Dll file created will dynamically store and update the data from the ManageDll [UI].
    - You can check the Dll file in the build directory of [Employeedata/debug].

**Employeedata-TESTING**

    - Open **tests** folder from Employeedata project in Qt Creator.
    - Clean and build it.
    - Now, goto to the build directory of **tests** in Employeedata project.
    - Open Qt terminal 5.6.3 in that **build-tests directory** having [EmployeedataTests.exe]. 
        - Run command :- ctest -V.
    - Check whether all testcases get passed.


## For Task3 - FTP

Build and run both.

**Server**
- Assign the Port number and start the server.
- Set the root directory to save the file from Client.

**Client**
- Enter the IP address [for ex. 127.0.0.1].
- Enter the Port Number same as of Server Port.
- Connect.
- Select the file to send.
- Send the file.

Get the pop up box the files sent and recieved in the server side.