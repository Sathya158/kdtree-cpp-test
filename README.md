# K-D Tree Implementation & Test Suite (C++17)

A multi-dimensional **k-d tree** (k-dimensional tree) written in modern C++ (C++17). Designed as a test-driven semester project, this repository implements spatial indexing operations along with a custom unit testing framework and an automated Makefile pipeline.

## 📌 Features & Capabilities

- **Dynamic Dimensioning:** Configurable for $k$-dimensional spatial data (defaults to 2D coordinates).
- **Core Operations:**
  - **Insertion:** Cyclically partitions space across dimensions at each depth level.
  - **Exact Point Search:** Recursive spatial matching across subtrees.
  - **Node Deletion:** Replaces target nodes using dimension-specific minimum finding (`findMin`).
  - **Range Queries:** Hyper-rectangle bounding-box searching (`minB` to `maxB`).
- **Testing Suite:** Built-in unit tests verifying core methods alongside intentional failure handling checks.
- **Cross-Platform Makefile:** Clean compilation support for both Windows (`mingw32-make`) and Linux/macOS (`make`).

---

## 🛠️ Build & Run Instructions

### Prerequisites
- GCC / G++ Compiler with C++17 support
- `make` or `mingw32-make`

### 1. Build and Run via Makefile
To compile and execute the test suite in a single command:

```bash
# On Linux / macOS:
make run

# On Windows (MinGW):
mingw32-make run
