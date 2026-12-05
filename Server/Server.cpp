#include <iostream>
#include <cstring>
#include <WinSock2.h>
#include <WS2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

int main() {
	const int PORT = 8080;

	WSADATA wsa;
	int result = WSAStartup(MAKEWORD(2, 2), &wsa);
	if (result != 0) {
		std::cerr << "WSAStartup failed " << result << std::endl;
		return 1;
	}

	// 1. creating the listening socket
	SOCKET listen_fd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (listen_fd == INVALID_SOCKET) {
		std::cerr << "socket failed " << WSAGetLastError() << "\n";
		return 1;
	}

	// allow quick restart without having the "addr already in use shite"
	BOOL opt = TRUE;
	setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR,
		reinterpret_cast<const char*>(&opt), sizeof(opt));

	// 2. bind all interfaces to port 8080 
	sockaddr_in addr{};
	addr.sin_family = AF_INET;
	addr.sin_addr.s_addr = INADDR_ANY;
	addr.sin_port = htons(PORT);

	if (bind(listen_fd, reinterpret_cast<sockaddr*> (&addr), sizeof(addr)) == SOCKET_ERROR) {
		std::cerr << "Bind failed" << WSAGetLastError() << "\n";
		closesocket(listen_fd);
		WSACleanup();
		return 1;
	}


	// 3 start listening 
	if (listen(listen_fd, SOMAXCONN) == SOCKET_ERROR) {
		std::cerr << "Listen failed : " << WSAGetLastError() << "\n";
		closesocket(listen_fd);
		WSACleanup();
		return 1;
	}
	std::cout << "Server listening on port " << PORT << "\n";

	// 4. accept clients one at a time
	while (true) {
		sockaddr_in client_addr{};
		int client_len = sizeof(client_addr);
		SOCKET client_fd = accept(listen_fd,
			reinterpret_cast<sockaddr*>(&client_addr),
			&client_len);

		if (client_fd == INVALID_SOCKET) {
			std::cerr << "accept failed : " << WSAGetLastError() << "\n";
			continue;
		}

		char ip[INET_ADDRSTRLEN];
		inet_ntop(AF_INET, &client_addr.sin_addr, ip, sizeof(ip));
		std::cout << "Client connected" << ip << "\n";

		// echo loop
		char buffer[1024];
		while (true) {
			int n = recv(client_fd, buffer, sizeof(buffer), 0);
			if (n == SOCKET_ERROR) {
				std::cerr << "recv failed :" << WSAGetLastError() << "\n";
				break;
			}
			if (n == 0) {
				std::cout << "Client disconnected\n";
				break;
			}

			//send() doesnt send everything in one call so we loop
			int sent = 0;
			while (sent < n) {
				int m = send(client_fd, buffer + sent, n - sent, 0);
				if (m == SOCKET_ERROR) {
					std::cerr << "send failed : " << WSAGetLastError() << "\n";
					break;
				}

				sent += m;
			}

		}

		closesocket(client_fd);
		WSACleanup();
		return 0;
	}
}