# 🚀 ESP32 Matrix Multiplication System

A high-performance Matrix Multiplication demonstration for ESP32, featuring parallel task management with FreeRTOS and heartbeat monitoring.

## ✨ Features

- **🔢 Matrix Multiplication Engine**: Efficient 4x4 integer matrix multiplication with loop unrolling for optimization.
- **🔄 Parallel Tasks**: Utilizes FreeRTOS to run matrix computations and heartbeat monitoring concurrently.
- **💓 Heartbeat Heartbeat**: A visual LED indicator (GPIO 2) that blinks with a randomized interval to signify system health.
- **📊 Real-time Logging**: Outputs computation results directly to the serial monitor.

## 🛠️ Hardware Requirements

- **ESP32 Development Board** (e.g., ESP32-WROOM-32)
- **Built-in LED** on GPIO 2 (or an external LED with a resistor)

## 📥 Installation & Setup

### Prerequisites

- [ESP-IDF](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/get-started/index.html) installed and configured.

### Cloning the Project

```bash
git clone https://github.com/Fuad123yuriygie/MatrixMultiplication.git
cd MatrixMultiplication
```

### Build & Flash

1.  **Set the Target**:
    ```bash
    idf.py set-target esp32
    ```
2.  **Build the Project**:
    ```bash
    idf.py build
    ```
3.  **Flash and Monitor**:
    ```bash
    idf.py -p (PORT) flash monitor
    ```

## 📂 Project Structure

```text
MatrixMultiplication/
├── main/
│   ├── CMakeLists.txt        # Component CMakes
│   └── MatrixMultiplication.c # Main Application Logic
├── CMakeLists.txt            # Project CMake
├── .gitignore                # Git exclusion rules
└── README.md                 # Project Documentation
```

## 📝 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

---
Built with ❤️ for ESP32 enthusiasts.
