#!/usr/bin/env python3
"""test_net_cards.py -- every network card MiniOS drives, on a real transfer.

Boots the image once per card model QEMU emulates, on a network whose
addresses appear nowhere in the source, and checks: the address comes from
DHCP, the gateway answers a ping, and a file large enough to go round every
buffer many times arrives whole and at a usable speed (docs/spec/network.md,
"Intel Gigabit" and "Receive window"). A last boot has the cable unplugged and
must reach the prompt and say so.

Usage: python3 tools/test_net_cards.py [--only MODEL]
Needs os.img and QEMU; KVM when available. The file is served from this
process on a free loopback port. Exits 0 printing NET CARDS OK, 1 otherwise.
"""
import argparse
import http.server
import json
import os
import socket
import subprocess
import sys
import tempfile
import threading
import time


class Config:
    """Every tunable of the test in one place."""
    ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    IMAGE = os.path.join(ROOT, "os.img")
    QEMU = os.environ.get("QEMU", "qemu-system-x86_64")
    MEMORY = "1024"
    CARDS = ("e1000", "e1000-82545em", "e1000e", "igb", "rtl8139", "virtio-net-pci")
    UNPLUGGED = "e1000e"
    GATEWAY = "192.168.77.1"
    ADDRESS = "192.168.77.50"
    NETWORK = "net=192.168.77.0/24,host=%s,dhcpstart=%s" % (GATEWAY, ADDRESS)
    PROMPT = b"miniOS> "
    BOOT_S = 120
    COMMAND_S = 60
    BYTES = 3000000
    SLOWEST_S = 15.0
    SCRIPT = "/tmp/get.py"


def payload():
    """The file: every byte value, with a period no buffer size shares."""
    return bytes((i * 7 + i // 251) % 256 for i in range(Config.BYTES))


def serve(data):
    """Serve data at every path from a thread; return the port."""
    class Handler(http.server.BaseHTTPRequestHandler):
        """Answers any GET with the file."""

        def do_GET(self):
            """Send the file."""
            self.send_response(200)
            self.end_headers()
            self.wfile.write(data)

        def log_message(self, format, *args):
            """Stay quiet."""

    server = http.server.ThreadingHTTPServer(("127.0.0.1", 0), Handler)
    threading.Thread(target=server.serve_forever, daemon=True).start()
    return server.server_address[1]


def script(port):
    """Shell lines that write the guest's download program."""
    lines = (
        "import socket", "s=socket.socket()",
        "s.connect(socket.getaddrinfo('%s',%d)[0][-1])" % (Config.GATEWAY, port),
        "end=bytes([13,10,13,10])", "s.send(b'GET / HTTP/1.0'+end)", "n=t=0", "b=b''",
        "while end not in b: b+=s.recv(4096)",
        "b=b[b.find(end)+4:] or s.recv(4096)",
        "while b:", " n+=len(b);t+=sum(b)", " b=s.recv(4096)", "print('GOT',n,t)")
    return ['echo "%s" %s %s' % (line, ">>" if i else ">", Config.SCRIPT) for i, line in enumerate(lines)]


class Guest:
    """One machine with one card, driven over its serial console."""

    def __init__(self, card, plugged=True):
        self.log = tempfile.NamedTemporaryFile(prefix="net_cards_")
        self.dir = tempfile.TemporaryDirectory(prefix="net_cards_")
        path = os.path.join(self.dir.name, "qmp")
        args = [Config.QEMU, "-m", Config.MEMORY, "-snapshot", "-S",
                "-drive", "file=%s,format=raw,if=ide" % Config.IMAGE,
                "-netdev", "user,id=n," + Config.NETWORK, "-device", card + ",netdev=n,id=card",
                "-qmp", "unix:%s,server=on,wait=off" % path,
                "-display", "none", "-serial", "stdio", "-no-reboot"]
        if os.access("/dev/kvm", os.W_OK):
            args.append("-enable-kvm")
        self.proc = subprocess.Popen(args, stdin=subprocess.PIPE, stdout=self.log, stderr=subprocess.STDOUT)
        self.start(path, plugged)

    def start(self, path, plugged):
        """Set the cable, then let the machine run."""
        end = time.time() + Config.COMMAND_S
        while not os.path.exists(path) and time.time() < end and self.proc.poll() is None:
            time.sleep(0.05)
        with socket.socket(socket.AF_UNIX) as sock:
            sock.connect(path)
            stream = sock.makefile("rw")
            stream.readline()
            for name, arguments in (("qmp_capabilities", {}), ("set_link", {"name": "card", "up": plugged}),
                                    ("cont", {})):
                stream.write(json.dumps({"execute": name, "arguments": arguments}) + "\n")
                stream.flush()
                while "return" not in json.loads(stream.readline() or '{"return": 0}'):
                    pass

    def text(self):
        """Everything printed so far."""
        with open(self.log.name, "rb") as handle:
            return handle.read()

    def wait(self, prompts, seconds):
        """Wait until that many prompts were printed."""
        end = time.time() + seconds
        while self.text().count(Config.PROMPT) < prompts:
            if time.time() > end or self.proc.poll() is not None:
                return False
            time.sleep(0.05)
        return True

    def run(self, line, seconds=Config.COMMAND_S):
        """Type a line; return what it printed, up to the next prompt."""
        before = self.text().count(Config.PROMPT)
        self.proc.stdin.write(line.encode() + b"\r")
        self.proc.stdin.flush()
        self.wait(before + 1, seconds)
        return self.text().split(Config.PROMPT)[before].decode("latin-1")

    def stop(self):
        """End the machine and drop its files."""
        self.proc.kill()
        self.proc.wait()
        self.log.close()
        self.dir.cleanup()


def check_card(card, port, data):
    """Yield (what, passed) for one card."""
    guest = Guest(card)
    try:
        yield "%s boots" % card, guest.wait(1, Config.BOOT_S)
        state = guest.run("net")
        yield "%s gets its address" % card, "ip       %s/24 dhcp" % Config.ADDRESS in state
        yield "%s pings the gateway" % card, "reply from" in guest.run("net ping " + Config.GATEWAY)
        for line in script(port):
            guest.run(line)
        began = time.time()
        got = guest.run("micropython " + Config.SCRIPT)
        took = time.time() - began
        yield "%s receives %d bytes whole" % (card, len(data)), "GOT %d %d" % (len(data), sum(data)) in got
        yield "%s does it in %.1f s" % (card, took), took < Config.SLOWEST_S
    finally:
        guest.stop()


def check_unplugged():
    """Yield (what, passed) for a machine without a cable."""
    guest = Guest(Config.UNPLUGGED, plugged=False)
    try:
        yield "no cable: boots", guest.wait(1, Config.BOOT_S)
        yield "no cable: says so", b"net: no cable connected" in guest.text()
    finally:
        guest.stop()


def main():
    """Run the checks, return the exit status."""
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--only", choices=Config.CARDS)
    only = parser.parse_args().only
    data = payload()
    port = serve(data)
    failed = 0
    runs = [check_card(card, port, data) for card in ((only,) if only else Config.CARDS)]
    for results in runs + ([] if only else [check_unplugged()]):
        for what, passed in results:
            print(("PASS " if passed else "FAIL ") + what, flush=True)
            failed += not passed
    print("NET CARDS FAIL" if failed else "NET CARDS OK")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
