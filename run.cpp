#include <windows.h>
#include <iostream>
#include <string>
#include <stdexcept>

HANDLE agent1_write,agent1_read;
HANDLE agent2_write,agent2_read;

PROCESS_INFORMATION startEngine(const std::string& exePath,
                                 HANDLE& hStdinWrite,
                                 HANDLE& hStdoutRead) {
    HANDLE hStdinRead, hStdoutWrite;

    SECURITY_ATTRIBUTES sa = { sizeof(SECURITY_ATTRIBUTES), NULL, TRUE };

    // Pipe dla stdin silnika
    if (!CreatePipe(&hStdinRead, &hStdinWrite, &sa, 0))
        throw std::runtime_error("CreatePipe stdin failed");

    // Pipe dla stdout silnika
    if (!CreatePipe(&hStdoutRead, &hStdoutWrite, &sa, 0))
        throw std::runtime_error("CreatePipe stdout failed");

    // Uchwyt do zapisu przez mediatora nie może być dziedziczony
    SetHandleInformation(hStdinWrite, HANDLE_FLAG_INHERIT, 0);
    SetHandleInformation(hStdoutRead, HANDLE_FLAG_INHERIT, 0);

    STARTUPINFOA si = {};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESTDHANDLES;
    si.hStdInput  = hStdinRead;
    si.hStdOutput = hStdoutWrite;
    si.hStdError  = GetStdHandle(STD_ERROR_HANDLE);

    PROCESS_INFORMATION pi = {};
    if (!CreateProcessA(exePath.c_str(), NULL, NULL, NULL,
                        TRUE, 0, NULL, NULL, &si, &pi))
        throw std::runtime_error("CreateProcess failed: " + exePath);

    CloseHandle(hStdinRead);
    CloseHandle(hStdoutWrite);

    return pi;
}

void writeToPipe(HANDLE hPipe, const std::string& data) {
    DWORD written;
    if (!WriteFile(hPipe, data.c_str(), (DWORD)data.size(), &written, NULL))
        throw std::runtime_error("WriteFile failed");
}

std::string readLineFromPipe(HANDLE hPipe) {
    std::string result;
    char ch;
    DWORD read;
    while (true) {
        if (!ReadFile(hPipe, &ch, 1, &read, NULL) || read == 0)
            throw std::runtime_error("ReadFile failed");
        if (ch == '\n') break;
        result += ch;
    }
    return result;
}

std::string readFromMediator(HANDLE hPipe) {
    std::string a = readLineFromPipe(hPipe) + "\n";
    std::string b = readLineFromPipe(hPipe) + "\n";
    std::string c = readLineFromPipe(hPipe) + "\n";
    return a + b + c;
}

int main(int argc, char* argv[]) {
    if (argc < 4) {
        std::cerr << "mediator.exe <silnik1.exe> <silnik2.exe> <depth>\n";
        return 1;
    }
    auto agent1_process = startEngine(argv[1],agent1_write,agent1_read);
    auto agent2_process = startEngine(argv[2],agent2_write,agent2_read);
    if (agent1_process.hProcess == NULL || agent2_process.hProcess == NULL) {
        std::cerr << "Failed to start one of the engines.\n";
        return 1;
    }
    if (argv[3] == NULL) {
        std::cerr << "Depth argument is missing.\n";
        return 1;
    }
    int depth = std::stoi(argv[3]);
    std::cout << "Engines started successfully. Depth: " << depth << "\n";
    std::cout << "Czekam na silnik1...\n"; std::cout.flush();
    std::string h1 = readLineFromPipe(agent1_read);
    std::string h2 = readLineFromPipe(agent2_read);
    std::cout<< "Silnik1: " << h1 << "\nSilnik2: " << h2 << "\n";
//TODO NIE WPROST COUT Z H1 TLYKO LINIJKA NIZEJ
    while (1){}
}


