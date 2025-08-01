
## 📡 UDPspy

**UDPspy** is a lightweight UDP packet sniffer written in C++. It listens on all interfaces and prints detailed information about each received UDP packet.

---

### 🔧 Requirements

* C++ compiler (`g++`)
* Linux
* Root privileges (required to open raw sockets)

---

### ⚙️ Build

Compile manually:

```bash
g++ main.cpp -o udp_spy
```

Or use the `Makefile`:

```bash
make
```

---

### 🚀 Run

Run with root privileges:

```bash
sudo ./udp_spy
```

---

### 📦 Output Example

```
📦 New UDP packet
From: xxx.xxx.xxx.xxx → To:x xx.xxx.xxx.xxx
Sender port      : 53
Receiver port    : 52024
UDP packet length: 93 byte
Payload (85 byte): xxxxx

```

The output shows:

* Source and destination IP
* Source and destination UDP ports
* Total length of the UDP datagram
* Payload in raw format (decoded as much as possible)

---

### 🧪 Testing

You can send test packets using tools like `netcat`:

```bash
echo "Test Message" | nc -u 127.0.0.1 8080
```

Or send packets from another device on the same network.

---

### 📁 Project Structure

```
UDPspy/
├── main.cpp        # Main source file
├── udp_spy         # Compiled binary (optional - should be gitignored)
├── Makefile        # Optional build file
└── README.md       # Project documentation
```

---