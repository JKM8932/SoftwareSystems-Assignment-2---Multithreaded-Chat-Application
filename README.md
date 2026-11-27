# Software Systems – Assignment 2: UDP Chat

A simple UDP client/server pair written in C. The client sends a message to the
server, and the server replies with information about the message and the client
that sent it.

## Files

| File | Description |
|------|-------------|
| `chat_server.c` | UDP server: listens on port `SERVER_PORT` (1400) and replies to each request |
| `chat_client.c` | UDP client: binds to `CLIENT_PORT`, sends a request to the server and prints the response |
| `udp.h` | Helper functions for opening sockets, filling in addresses, and reading/writing over UDP |
| `test.sh` | Script that compiles, starts the server, runs the client against a set of test inputs, then stops the server |

## Building and running

```bash
gcc chat_server.c -o chat_server
gcc chat_client.c -o chat_client

./chat_server &    # run the server in the background (prints its PID)
./chat_client      # send a request and print the server's response
kill <PID>         # stop the server
```

Or run everything automatically:

```bash
./test.sh
