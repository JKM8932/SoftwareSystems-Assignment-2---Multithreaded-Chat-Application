#!/bin/bash
# Usage: ./test.sh
# Compiles the server and client, starts the server in the background,
# runs the client once per test input, then kills the server.

cd "$(dirname "$0")"

# 1. Compile both (stop if either fails)
gcc chat_server.c -o chat_server || exit 1
gcc chat_client.c -o chat_client || exit 1

# 2. Start the server in the background, saving its output to a log
./chat_server > server.log 2>&1 &
SERVER_PID=$!          # $! = PID of the last background process
echo "Server started (PID $SERVER_PID)"

# 3. Make sure the server is killed when the script exits,
#    even if it crashes or you press Ctrl+C
cleanup() {
    kill "$SERVER_PID" 2>/dev/null
    wait "$SERVER_PID" 2>/dev/null   # suppresses the "Terminated" message
    echo "Server stopped (PID $SERVER_PID)"
}
trap cleanup EXIT

sleep 0.5              # give the server a moment to bind its port

# 4. Test inputs: add or remove lines here
tests=(
    "hello"
    "HELLO"
    "Hello"
    "HELLO WORLD"
    "123"
)

for t in "${tests[@]}"; do
    echo "---- input: \"$t\""
    ./chat_client "$t"
done
