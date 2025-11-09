#include <iostream>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <cstring>
#include <iomanip>
#include <vector>
#include <fstream>

using namespace std;

string getPermissions(mode_t mode) {
    string permissions;
    permissions += (S_ISDIR(mode)) ? 'd' : '-';
    permissions += (mode & S_IRUSR) ? 'r' : '-';
    permissions += (mode & S_IWUSR) ? 'w' : '-';
    permissions += (mode & S_IXUSR) ? 'x' : '-';
    permissions += (mode & S_IRGRP) ? 'r' : '-';
    permissions += (mode & S_IWGRP) ? 'w' : '-';
    permissions += (mode & S_IXGRP) ? 'x' : '-';
    permissions += (mode & S_IROTH) ? 'r' : '-';
    permissions += (mode & S_IWOTH) ? 'w' : '-';
    permissions += (mode & S_IXOTH) ? 'x' : '-';
    return permissions;
}

void listFiles() {
    char currentDir[1024];
    getcwd(currentDir, sizeof(currentDir));

    DIR *directory;
    struct dirent *entry;
    struct stat fileStats;

    directory = opendir(currentDir);
    if (!directory) {
        perror("Unable to open directory");
        return;
    }

    cout << "\n Current Directory: " << currentDir << endl;
    cout << "---------------------------------------------------------------\n";
    cout << setw(25) << left << "Name" << setw(12) << "Type" << "Permissions" << endl;
    cout << "---------------------------------------------------------------\n";

    while ((entry = readdir(directory)) != nullptr) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
            continue;

        string fullPath = string(currentDir) + "/" + entry->d_name;
        stat(fullPath.c_str(), &fileStats);

        string fileType = (S_ISDIR(fileStats.st_mode)) ? "DIR" : "FILE";
        string perms = getPermissions(fileStats.st_mode);

        cout << setw(25) << left << entry->d_name << setw(12) << fileType << perms << endl;
    }

    closedir(directory);
}

void changeDirectory(const string &directoryName) {
    if (chdir(directoryName.c_str()) == 0)
        cout << " Changed directory to: " << directoryName << endl;
    else
        perror(" Failed to change directory");
}

void copyFile(const string &sourceFile, const string &destinationFile) {
    ifstream source(sourceFile, ios::binary);
    ofstream destination(destinationFile, ios::binary);

    if (!source) {
        cout << " Source file not found.\n";
        return;
    }
    if (!destination) {
        cout << " Failed to create destination file.\n";
        return;
    }

    destination << source.rdbuf();
    cout << " File copied successfully!\n";
}

void moveFile(const string &sourceFile, const string &destinationFile) {
    if (rename(sourceFile.c_str(), destinationFile.c_str()) == 0)
        cout << " File moved successfully!\n";
    else
        perror(" Failed to move file");
}

void deleteFile(const string &fileName) {
    if (remove(fileName.c_str()) == 0)
        cout << " File deleted successfully!\n";
    else
        perror(" Failed to delete file");
}

void createFile(const string &fileName) {
    ofstream file(fileName);
    if (file)
        cout << " File created successfully: " << fileName << endl;
    else
        cout << " Failed to create file.\n";
    file.close();
}

void searchFile(const string &basePath, const string &targetName) {
    DIR *directory;
    struct dirent *entry;
    directory = opendir(basePath.c_str());
    if (!directory) return;

    while ((entry = readdir(directory)) != nullptr) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
            continue;

        string fullPath = basePath + "/" + entry->d_name;
        if (strstr(entry->d_name, targetName.c_str()) != nullptr)
            cout << " Found: " << fullPath << endl;

        if (entry->d_type == DT_DIR)
            searchFile(fullPath, targetName);
    }
    closedir(directory);
}

void viewPermissions(const string &fileName) {
    struct stat fileStats;
    if (stat(fileName.c_str(), &fileStats) == 0)
        cout << " Permissions for " << fileName << ": " << getPermissions(fileStats.st_mode) << endl;
    else
        perror(" Failed to get file information");
}

void changePermissions(const string &fileName, const string &permissionString) {
    mode_t mode = 0;

    if (permissionString.size() != 9) {
        cout << " Invalid format! Use 9 characters like rwxr-xr--\n";
        return;
    }

    if (permissionString[0] == 'r') mode |= S_IRUSR;
    if (permissionString[1] == 'w') mode |= S_IWUSR;
    if (permissionString[2] == 'x') mode |= S_IXUSR;
    if (permissionString[3] == 'r') mode |= S_IRGRP;
    if (permissionString[4] == 'w') mode |= S_IWGRP;
    if (permissionString[5] == 'x') mode |= S_IXGRP;
    if (permissionString[6] == 'r') mode |= S_IROTH;
    if (permissionString[7] == 'w') mode |= S_IWOTH;
    if (permissionString[8] == 'x') mode |= S_IXOTH;

    if (chmod(fileName.c_str(), mode) == 0)
        cout << " Permissions updated successfully!\n";
    else
        perror(" Failed to change permissions");
}

int main() {
    char userChoice;
    string inputName, outputName;

    cout << "===  Console File Explorer ===" << endl;

    while (true) {
        listFiles();

        cout << "\nAvailable Actions:\n";
        cout << " [C] Change directory\n";
        cout << " [B] Go to parent directory\n";
        cout << " [1] Copy a file\n";
        cout << " [2] Move a file\n";
        cout << " [3] Delete a file\n";
        cout << " [4] Create a new file\n";
        cout << " [5] Search for a file or folder\n";
        cout << " [6] View file permissions\n";
        cout << " [7] Change file permissions\n";
        cout << " [Q] Quit program\n";
        cout << "Enter your choice: ";
        cin >> userChoice;

        switch (userChoice) {
            case 'C': case 'c':
                cout << " Enter the name of the directory to open: ";
                cin >> inputName;
                changeDirectory(inputName);
                break;

            case 'B': case 'b':
                changeDirectory("..");
                cout << " Moved to parent directory.\n";
                break;

            case '1':
                cout << "Enter the source file name: ";
                cin >> inputName;
                cout << "Enter the destination file name: ";
                cin >> outputName;
                copyFile(inputName, outputName);
                break;

            case '2':
                cout << "Enter the source file name: ";
                cin >> inputName;
                cout << "Enter the destination file name: ";
                cin >> outputName;
                moveFile(inputName, outputName);
                break;

            case '3':
                cout << "Enter the file name to delete: ";
                cin >> inputName;
                deleteFile(inputName);
                break;

            case '4':
                cout << "Enter the name for the new file: ";
                cin >> inputName;
                createFile(inputName);
                break;

            case '5': {
                cout << "Enter the file or folder name to search for: ";
                cin >> inputName;
                char currentDir[1024];
                getcwd(currentDir, sizeof(currentDir));
                cout << " Searching inside: " << currentDir << endl;
                searchFile(currentDir, inputName);
                break;
            }

            case '6':
                cout << "Enter the file name to view permissions: ";
                cin >> inputName;
                viewPermissions(inputName);
                break;

            case '7':
                cout << "Enter the file name to change permissions: ";
                cin >> inputName;
                cout << "Enter new permissions (e.g., rwxr-xr--): ";
                cin >> outputName;
                changePermissions(inputName, outputName);
                break;

            case 'Q': case 'q':
                cout << " Exiting File Explorer. Goodbye!\n";
                return 0;

            default:
                cout << " Invalid choice! Please try again.\n";
        }
    }
}
