#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>
#include <string>

#pragma comment(lib, "ws2_32.lib") //MSVC only

int main() {

	const char* SERVER_IP = "127.0.0.1";
	const int PORT = 8080;
	WSAData wsa;

	int result = WSAStartup(MAKEWORD(2, 2), &wsa);
	if (result != 0) {
		std::cerr << "WSAStartup failed : " << result << "\n";
		return 1;
	}

	SOCKET fd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (result != 0) {
		std::cerr << "WSAStartup failed :" << result << "\n";
		return 1;
	}

	sockaddr_in server{};
	server.sin_family = AF_INET;
	server.sin_port = htons(PORT);
	inet_pton(AF_INET, SERVER_IP, &server.sin_addr);

	if (connect(fd, reinterpret_cast<sockaddr*>(&server), sizeof(server)) == SOCKET_ERROR) {
		std::cerr << "connect failed" << WSAGetLastError() << "\n";
		closesocket(fd);
		WSACleanup();
		return 1;
	}
	std::cout << "Connected. Type a message (Ctrl + Z then Enter to q) : \n";


	std::string line;
	while (std::getline(std::cin, line)) {
		line += '\n';

		if (send(fd, line.c_str(), static_cast<int>(line.size()), 0) == SOCKET_ERROR) {
			std::cerr << "send failed : " << WSAGetLastError << "\n";
			break;
		}

		char buffer[1024];
		int n = recv(fd, buffer, sizeof(buffer) - 1, 0);
		if (n <= 0) break;
		buffer[n] = '\0';
		std::cout << "Echo : " << buffer;
	}

	closesocket(fd);
	WSACleanup();
	return 0;

}