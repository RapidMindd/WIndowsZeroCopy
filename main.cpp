#include <winsock2.h>
#include <windows.h>

int main()
{
  WSADATA data{};
  if (WSAStartup(MAKEWORD(2, 2), &data) != 0) return 1;
  WSACleanup();
  return 0;
}
