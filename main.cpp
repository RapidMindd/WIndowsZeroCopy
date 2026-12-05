#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <mswsock.h>

#include <cstdlib>
#include <iostream>
#include <string>

int main(int argc, char** argv)
{
  if (argc != 4) {
    std::cerr << "Usage: sender <IPv4 address> <port> <input file>\n";
    return 1;
  }

  int length = MultiByteToWideChar(CP_ACP, 0, argv[3], -1, nullptr, 0);
  if (length == 0) {
    std::cerr << "Invalid file path\n";
    return 1;
  }
  std::wstring path(length, L'\0');
  if (MultiByteToWideChar(CP_ACP, 0, argv[3], -1, path.data(), length) == 0) {
    std::cerr << "Could not convert file path\n";
    return 1;
  }

  WSADATA data{};
  if (WSAStartup(
    MAKEWORD(2, 2), &data) != 0) {
    std::cerr << "WSAStartup failed\n";
    return 1;
  }

  SOCKET connection = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
  HANDLE file = INVALID_HANDLE_VALUE;
  int result = 1;
  sockaddr_in address{};
  address.sin_family = AF_INET;
  int port = std::atoi(argv[2]);
  address.sin_port = htons(static_cast<unsigned short>(port));

  if (connection == INVALID_SOCKET) {
    std::cerr << "socket failed\n";
  } else if (port < 1 || port > 65535 || InetPtonA(AF_INET, argv[1], &address.sin_addr) != 1) {
    std::cerr << "Invalid address or port\n";
  } else if (connect(connection, reinterpret_cast<sockaddr*>(&address), sizeof(address)) == SOCKET_ERROR) {
    std::cerr << "connect failed\n";
  } else {
    file = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                       FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
      std::cerr << "Could not open input file\n";
    } else if (!TransmitFile(connection, file, 0, 0, nullptr, nullptr, 0)) {
      std::cerr << "TransmitFile failed: " << WSAGetLastError() << '\n';
    } else {
      std::cout << "File sent\n";
      result = 0;
    }
  }

  if (file != INVALID_HANDLE_VALUE) CloseHandle(file);
  if (connection != INVALID_SOCKET) closesocket(connection);
  WSACleanup();
  return result;
}
