#ifndef UNICODE
#define UNICODE
#endif

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif // !WIN32_LEAN_AND_MEAN

#include <iostream>
#include <print>
#include <winsock2.h>
#include <ws2tcpip.h>

#include "../include/http-parser.h"

#pragma comment(lib, "Ws2_32.lib")

static void readAndPrint(SOCKET socket) {
  constexpr std::size_t bufferSize{8192};
  char buffer[bufferSize]{};

  const int bytesRead{recv(socket, buffer, sizeof(buffer) - 1, 0)};

  if (bytesRead < 0) {
    std::println(std::cerr, "recv failed: {0}", WSAGetLastError());
    return;
  }

  buffer[bytesRead] = '\0';
  std::println(std::cerr, "Received {0} bytes:\n{1}", bytesRead, buffer);
}

int main() {
  WSADATA wsaData;
  if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
    std::println(std::cerr, "WSAStartup failed: {0}", WSAGetLastError());
    return 1;
  }

  if (LOBYTE(wsaData.wVersion) != 2 || HIBYTE(wsaData.wVersion) != 2) {
    std::println(std::cerr, "version 2.2 of winsock not available");
    WSACleanup();
    return 1;
  }

  const SOCKET listenSocket{socket(AF_INET, SOCK_STREAM, IPPROTO_TCP)};

  if (listenSocket == INVALID_SOCKET) {
    std::println(std::cerr, "socket failed: {0}", WSAGetLastError());
    WSACleanup();
    return 1;
  }

  sockaddr_in service{};
  service.sin_family = AF_INET;
  service.sin_port = htons(8080);
  service.sin_addr.s_addr = htons(INADDR_ANY);

  int bindResult{bind(listenSocket, reinterpret_cast<SOCKADDR *>(&service),
                      sizeof(service))};
  if (bindResult == SOCKET_ERROR) {
    std::println(std::cerr, "bind failed: {0}", WSAGetLastError());
    closesocket(listenSocket);
    WSACleanup();
    return 1;
  }

  if (listen(listenSocket, SOMAXCONN) == SOCKET_ERROR) {
    std::println(std::cerr, "listen failed: {0}", WSAGetLastError());
    closesocket(listenSocket);
    WSACleanup();
    return 1;
  }

  std::println("waiting for client to connect...");

  sockaddr_in clientAddress{};
  socklen_t clientAddressSize{sizeof(clientAddress)};

  SOCKET clientSocket{accept(listenSocket,
                             reinterpret_cast<SOCKADDR *>(&clientAddress),
                             &clientAddressSize)};
  if (clientSocket == INVALID_SOCKET) {
    std::println("accept failed: {0}", WSAGetLastError());
    closesocket(listenSocket);
    WSACleanup();
    return 1;
  }

  std::println("accepted connection from {0}:{1}",
               inet_ntoa(clientAddress.sin_addr),
               ntohs(clientAddress.sin_port));

  // read from socket and do stuff
  // readAndPrint(clientSocket);

  HttpParser parser{};
  constexpr std::size_t bufferSize{8192};
  char buffer[bufferSize]{};

  const int bytesRead{recv(clientSocket, buffer, sizeof(buffer) - 1, 0)};

  buffer[bytesRead] = '\0';
  std::println("Received {0} bytes:\n{1}", bytesRead, buffer);

  parser.parse(buffer, static_cast<std::size_t>(bytesRead));

  std::string_view response{"HTTP/1.1 200 OK\r\n"
                            "Content-Length: 13\r\n"
                            "Content-Type: text/plain\r\n"
                            "\r\n"
                            "Hello, World!"};
  send(clientSocket, response.data(), static_cast<int>(response.size()), 0);

  closesocket(clientSocket);
  closesocket(listenSocket);
  WSACleanup();
  return 0;
}
