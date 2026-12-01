# Software Systems – Assignment 2: UDP Chat

A simple UDP client/server pair written in C. The client sends a message to the
server, and the server replies with information about the message and the client
that sent it.

**For specific detail on what has changed from the last section, please check `changelog.md`**

## Files

| File | Description |
|------|-------------|
| `chat_server.c` | UDP server: listens on port `SERVER_PORT` (1400) and replies to each request |
| `chat_client.c` | UDP client: binds to `CLIENT_PORT`, sends a request to the server and prints the response |
| `udp.h` | Helper functions for opening sockets, filling in addresses, and reading/writing over UDP |
| `test.sh` | A shell script that tests the header and the C files together in an automated fashion |

## Building and running

```bash
gcc chat_server.c -o chat_server
gcc chat_client.c -o chat_client

./chat_server &    # run the server in the background (prints its PID)
./chat_client      # send a request and print the server's response
kill <PID>         # stop the server
```


OR, for automated testing:

```bash
# runs an automated test, where a chat server is initialised in the background, and chat client is also initialised
# server in background is automatically killed at the end of script

./test.sh          
```