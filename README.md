# Operating Systems Project: PAM-Authenticated Key-Value Store

This university project is a Linux-based key-value store composed of a loadable
kernel module, a TCP server, a command-line client, and persistence tools.

The kernel module stores entries in a hash table and exposes them through
`/proc/kvstore`. A multithreaded C server authenticates clients with PAM and
translates network operations into procfs commands. The client provides an
interactive terminal interface for inserting, retrieving, and deleting entries.

## Features

- Loadable Linux kernel module backed by a hash table
- `/proc/kvstore` interface with `SET`, `GET`, and `DEL` commands
- PAM-based user authentication
- Multithreaded TCP server
- Interactive C client
- Save/load support for persistence across module reloads
- Shell scripts for concurrent performance and basic stress testing

## Architecture

- `kvstore/kvstore.c` implements the kernel module. It creates
  `/proc/kvstore`, manages entries, and provides read/write locking for safe
  access.
- `server.c` listens for TCP clients, authenticates credentials through PAM,
  processes commands, and forwards them to `/proc/kvstore`.
- `client.c` connects to the server and provides an interactive command prompt.
- `kvstore_io.c` saves all entries to a text file or loads entries from one.
- `scripts/` contains helper scripts for starting/stopping the module and
  generating reader/writer activity.
- `test.sh` and `parallell.sh` provide automated client and concurrent load
  testing.

## Requirements

Linux is required. The project has been designed for a system with:

- GCC
- GNU Make
- Linux kernel headers matching the running kernel
- POSIX threads support
- PAM development headers and libraries
- `insmod`, `rmmod`, and `expect` for module and test workflows

For Debian/Ubuntu-based systems, the required packages may include:

```bash
sudo apt install build-essential linux-headers-$(uname -r) libpam0g-dev expect
```

## Build

Build the kernel module:

```bash
cd kvstore
make
cd ..
```

Build the server, client, and persistence utility:

```bash
make
```

To remove compiled application binaries:

```bash
make clean
```

Use `make clean` inside `kvstore/` to remove kernel-module build artifacts.

## Start the Store

Load the kernel module:

```bash
sudo insmod kvstore/kvstore.ko
```

Verify that `/proc/kvstore` exists:

```bash
ls -l /proc/kvstore
```

Start the server on the default port (`8088`):

```bash
sudo ./server
```

An alternate port can be supplied:

```bash
sudo ./server 9000
```

## Run the Client

Connect to the local server:

```bash
./client
```

The client accepts an optional port and server address:

```bash
./client 9000 127.0.0.1
```

Enter valid system credentials at the username and password prompts.

Available interactive commands are:

```text
insert <key> <value>
lookup <key>
delete <key>
exit
```

Examples:

```text
insert color blue
lookup color
delete color
```

The PAM service name used by the server is `kvstore`. PAM must therefore have a
configuration for that service on the host.

## Persistence

Save the current store:

```bash
./kvstore_io save kvstore_data.txt
```

Load entries from a file:

```bash
./kvstore_io load kvstore_data.txt
```

Running `./kvstore_io` without arguments prints its usage information.

The helper script [scripts/stop.sh](scripts/stop.sh) saves the default data file
and unloads the module. [scripts/start.sh](scripts/start.sh) loads the module
and the default data file; invoke both scripts with suitable privileges.

## Stop the Store

Save data and unload the kernel module:

```bash
./kvstore_io save kvstore_data.txt
sudo rmmod kvstore
```

Stop the server with `Ctrl+C`.
