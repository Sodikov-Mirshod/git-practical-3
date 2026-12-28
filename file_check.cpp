// Checks a file before upload: allowed type and maximum size.
#include <cassert>
#include <cctype>
#include <iostream>
#include <string>
using namespace std;

const long long MB = 1024LL * 1024LL;
const long long MAX_SIZE = 200 * MB;

string getExtension(string fileName) {
    size_t dot = fileName.rfind('.');
    if (dot == string::npos) {
        return "";
    }
    string ext = fileName.substr(dot + 1);
    for (char &c : ext) {
        c = tolower(static_cast<unsigned char>(c));
    }
    return ext;
}

// Returns "Format accepted" or a message that explains the problem.
string checkFile(string fileName, long long size) {
    string ext = getExtension(fileName);
    if (ext != "pdf" && ext != "docx" && ext != "zip") {
        return "Only PDF, DOCX and ZIP files are accepted";
    }
    if (size <= 0) {
        return "The file is empty";
    }
    if (size > MAX_SIZE) {
        // Round up, so a file just over the limit is not shown as 200 MB
        long long shownSize = (size + MB - 1) / MB;
        return "File is " + to_string(shownSize) + " MB, the limit is 200 MB";
    }
    return "Format accepted";
}

int main() {
    assert(checkFile("report.pdf", 40 * MB) == "Format accepted");
    assert(checkFile("REPORT.PDF", 40 * MB) == "Format accepted");
    assert(checkFile("project.zip", 200 * MB) == "Format accepted");
    assert(checkFile("project.zip", 200 * MB + 1) == "File is 201 MB, the limit is 200 MB");
    assert(checkFile("project.zip", 260 * MB) == "File is 260 MB, the limit is 200 MB");
    assert(checkFile("game.exe", 5 * MB) == "Only PDF, DOCX and ZIP files are accepted");
    assert(checkFile("report", 5 * MB) == "Only PDF, DOCX and ZIP files are accepted");
    assert(checkFile("report.pdf", 0) == "The file is empty");
    cout << "All file check tests passed" << endl;
    return 0;
}
