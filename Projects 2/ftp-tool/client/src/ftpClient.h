#ifndef FTPCLIENT_H
#define FTPCLIENT_H

#include <string>
#include <vector>

class FTPClient {
public:
    FTPClient(const std::string& serverAddress, int port);
    bool connect();
    void selectFiles();
    void transferFiles();

private:
    std::string serverAddress;
    int port;
    std::vector<std::string> filesToTransfer;

    void updateProgress(size_t transferredBytes, size_t totalBytes);
};

#endif // FTPCLIENT_H
