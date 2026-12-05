#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>

#include <cstdlib>
#include <iostream>
#include <string>

int main(int argc, char** argv)
{
  if (argc != 3) {
    std::cerr << "Usage: receiver <port> <output file>\n";
    return 1;
  }

  int port = std::atoi(argv[1]);
  if (port < 1 || port > 65535) {
    std::cerr << "Invalid port\n";
    return 1;
  }

  int length = MultiByteToWideChar(CP_ACP, 0, argv[2], -1, nullptr, 0);
  if (length == 0) {
    std::cerr << "Invalid file path\n";
    return 1;
  }
  std::wstring path(length, L'\0');
  if (MultiByteToWideChar(CP_ACP, 0, argv[2], -1, path.data(), length) == 0) {
    std::cerr << "Could not convert file path\n";
    return 1;
  }

  WSADATA data{};
  if (WSAStartup(MAKEWORD(2, 2), &data) != 0) {
    std::cerr << "WSAStartup failed\n";
    return 1;
  }

  SOCKET listener = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
  SOCKET connection = INVALID_SOCKET;
  HANDLE file = INVALID_HANDLE_VALUE;
  int result = 1;
  sockaddr_in address{};
  address.sin_family = AF_INET;
  address.sin_port = htons(static_cast<unsigned short>(port));
  address.sin_addr.s_addr = INADDR_ANY;

  if (listener == INVALID_SOCKET ||
      bind(listener, reinterpret_cast<sockaddr*>(&address), sizeof(address)) == SOCKET_ERROR ||
      listen(listener, 1) == SOCKET_ERROR) {
    std::cerr << "Could not start listener\n";
  } else {
    std::cout << "Waiting for a connection\n";
    connection = accept(listener, nullptr, nullptr);
    if (connection == INVALID_SOCKET) {
      std::cerr << "accept failed\n";
    } else {
      file = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
      if (file == INVALID_HANDLE_VALUE) {
        std::cerr << "Could not create output file\n";
      } else {
        char buffer[65536];
        int received;
        result = 0;
        while ((received = recv(connection, buffer, sizeof(buffer), 0)) > 0) {
          DWORD written = 0;
          if (!WriteFile(file, buffer, received, &written, nullptr) || written != static_cast<DWORD>(received)) {
            std::cerr << "WriteFile failed\n";
            result = 1;
            break;
          }
        }
        if (received == SOCKET_ERROR) {
          std::cerr << "recv failed\n";
          result = 1;
        }
        if (result == 0) std::cout << "File received\n";
      }
    }
  }

  if (file != INVALID_HANDLE_VALUE) CloseHandle(file);
  if (connection != INVALID_SOCKET) closesocket(connection);
  if (listener != INVALID_SOCKET) closesocket(listener);
  WSACleanup();
  return result;
}
