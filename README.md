# PRATHAM AI v2.0 — Voice-Guided Grade-1 FLN App for QNX 8.0

**PRATHAM AI v2.0** is an offline-capable, voice-guided Foundational Literacy and Numeracy (FLN) learning kiosk built natively for **QNX Neutrino RTOS 8.0 (QNX SDP 8.0)**. Designed for Grade-1 classrooms in India (Hindi & English), it runs as a lightweight embedded C HTTP server (`pratham_qnx_server`) on QNX 8.0 targets (`x86_64` and `aarch64`).

https://prathan-ai-next.sharmadeepkumar-786.workers.dev/

- **Author:** Deepak Sharma (Yamuna Nagar, Haryana, India)
- **License:** MIT License

---

## Repository Structure

- `Makefile` — QNX SDP 8.0 build rules using `qcc` (`gcc_ntox86_64` and `gcc_ntoaarch64le`)
- `src/pratham_qnx_server.c` — Native QNX Neutrino RTOS 8.0 C server using `<sys/neutrino.h>`, `<sys/syspage.h>`, and QNX `libsocket`
- `src/web/index.html` — Bilingual (Hindi/English) Voice-Guided FLN learning interface with Web Speech synthesis and printable student certificates
- `LICENSE` — MIT Open Source License

---

## Building & Running on QNX 8.0 (QNX SDP 8.0)

### 1. Source the QNX SDP 8.0 Environment
```bash
source ~/qnx800/qnxsdp-env.sh
```

### 2. Compile for QNX 8.0 (`x86_64` QEMU / Target)
```bash
make
```
*(To cross-compile for Raspberry Pi 4 / ARM64 QNX 8.0 target, run `make aarch64`.)*

### 3. Deploy and Run on QNX 8.0 Target
Copy `build/pratham_qnx_server` and `src/web/index.html` to your QNX 8.0 target (preserving the `src/web/index.html` relative path), then execute:
```bash
./build/pratham_qnx_server
```
The QNX Neutrino RTOS 8.0 server starts on port `8080`. Open `http://<QNX-TARGET-IP>:8080` in the QNX kiosk browser to run the FLN lessons, or verify system status at `http://<QNX-TARGET-IP>:8080/health`.
