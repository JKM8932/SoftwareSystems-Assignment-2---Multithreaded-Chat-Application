## Changelog

### Client IP address in server response
- The server now converts the client's address (`client_address.sin_addr`) to a
  readable string with `inet_ntop()` and includes the client's IP in its reply.

### Client port numbers
- Changed the client's port (`CLIENT_PORT`) to several different values and ran
  the client with each, to confirm the server replies correctly to whichever port
  the request came from.

### Upper / lower / mixed case classification
- The server checks each character of `client_request` with `isupper()` /
  `islower()` (from `<ctype.h>`) and reports in `server_response` whether the
  message is in **upper case**, **lower case**, **mixed case**, or contains
  **no letters** (special characters only).
- Non-letter characters such as spaces, digits and punctuation are ignored when
  classifying.

### Automated test script (`test.sh`)
- Compiles both programs, starts the server in the background and records its PID.
- Runs the client once for each input in the `tests` list.
- Kills the server automatically when the script finishes (or is interrupted),
  so no stray server is left holding the port.
- Server output is saved to `server.log`.
