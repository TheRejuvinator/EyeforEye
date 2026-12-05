# ⚔️ EyeforEye

> A C++ console turn-based combat simulator where you fight AI opponents trained with tabular Q-learning (to be finished).

[![Version](https://img.shields.io/badge/version-0.0.1-9b59b6.svg)](https://github.com/m0nika5658/Combatsimulator)
[![C++](https://img.shields.io/badge/C%2B%2B-17-blue.svg)](https://en.cppreference.com/w/cpp)
[![Build](https://img.shields.io/badge/build-make-success.svg)](./Makefile)
[![Last Commit](https://img.shields.io/github/last-commit/TheRejuvinator/EyeforEye)](https://github.com/TheRejuvinator/EyeforEye/commits)
[![License](https://img.shields.io/badge/license-Apache--2.0-green.svg)](https://www.apache.org/licenses/LICENSE-2.0)

---

## 🗂️ Project Structure

```
EyeforEye/
├── main.cpp          # Entry point — Player class + demo
├── game.cpp          # Core combat logic — RPS turn order, fight loop, playout
├── Ai.cpp            # 
├── Makefile          # Build targets: build, clean, rebuild
├── README.md         # This documentation
├── headers/
│   ├── game.hpp      # Game class, Fighter_API::Fighter, Action/gamestate enums
│   ├── ai.hpp        # 
│   └── helpers.hpp   # Utility helpers — ReadInt, ReadNames, Dialog, etc.
├── Json/
│   ├── Names.json          # Name pool for procedural NPC naming
│   └── Names_Modded.json   # Modded name pool
└── save/
    └── save.txt    # Character save file (created automatically)
```

---

## 🚧 Progress

> Each `█` block = 5%, a full bar is 20 blocks.

| Task | Status | Progress |
|:-----|:-------|:---------|
| 🎮 Gameplay functionality (without the training AI stuff) | 🚧 In progress | `[██████████████████░░]` 95% |
| 🧠 Q-learning core (state encoding, Q-table, ε-greedy, Bellman update) | ⏳ Not started | `[░░░░░░░░░░░░░░░░░░]` 0% |
| 🏋️ Self-play training loop (episodes, ε decay, reward shaping) | ⏳ Not started | `[░░░░░░░░░░░░░░░░░░]` 0% |
| ⚖️ Difficulty tiers via ε / Q-table variants (AI / NPC) | ⏳ Not started | `[░░░░░░░░░░░░░░░░░░]` 0% |

**Overall progress: `[████░░░░░░░░░░░░░░░░░░]` ≈ 20%**

---

## 🔨 Building

Compile the project and produce the **`eyeforeye`** executable:

```bash
make
```

Warnings are off by default; to build with them:

```bash
make WARN=1
```

---

## ▶️ Running

Run the built executable:

```bash
./eyeforeye
```

## 📋 Makefile Targets

| Command        | Description                            |
|:---------------|:---------------------------------------|
| `make`         | Build the project                      |
| `make clean`   | Remove build artifacts                 |
| `make rebuild` | Clean and rebuild in one step          |

---

## ❓ FAQ

**It's not running — what should I check?**
First make sure the project is actually built — run `make` before executing `./eyeforeye`. If you get a "command not found" error, the executable hasn't been built (or isn't in your `PATH`). On Linux/macOS, prefix the command with `./` to run the local binary. If the build itself fails, try `make rebuild` to start from a clean state.

**What platforms does this support?**
Linux, macOS, and Windows are all supported out of the box — no extra installation is required on any of them. The same `make` commands work as-is everywhere.

**Where is the save file?**
The game writes to `save/save.txt`. If the `save/` folder doesn't exist, the game creates it automatically before saving. If `save/save.txt` doesn't exist, the game creates a new character and saves it; otherwise it loads your previous character from there. Delete `save/save.txt` to start fresh.

**Which compiler flags are used?**
The `Makefile` compiles with `-std=c++17`. Warnings are disabled by default — pass `WARN=1` to build with warnings enabled (`-Wall -Wextra`), e.g. `make WARN=1`.

---

## 📚 License
Copyright © 2026 Thorn

Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at <http://www.apache.org/licenses/LICENSE-2.0>.

Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.
