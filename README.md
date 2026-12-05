TLDR : This project is a small project i wanted to do for fun since i havent used winsock before,

# TCP Echo Server and client

TCP echo server and client written in c++ using winsock

## Features
- server accepts a client connection and echoes back any 'message' received
- client sends lines of text and prints the echoed response

## Build
Coded this in Visual Studio, so open to solutio there set platform to x64 and build.

## Run
1. Start the server
2. Start the client and type a message
3. Press Ctrl + Z then Enter to quit the client

## What i learned
- The TCP socket lifecycle
- Handling partial sends and receives ( took me longer than i should have to remember messages can be send via multiple packets)
- Winsock init and its error handling 
