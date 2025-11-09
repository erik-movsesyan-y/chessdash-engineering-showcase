# ChessDash — Game Showcase

> Step into a world where classic chess meets innovation! **ChessDash** reimagines the traditional board with exciting twists, dynamic rules, and immersive gameplay. Designed for both seasoned players and curious newcomers, ChessDash challenges strategy and creativity like never before.

---

## 🎮 Overview

**ChessDash** is a cross-platform chess-based game built on a custom C++ game engine (**Mangl**).  
It blends classic chess fundamentals with modern, fast-paced mechanics and optional variants to keep every match fresh and tactical.

- **Platforms:** iOS & Android (App Store & Play Market)
- **Status:** Published
- **Monetization:** (add note if applicable: free, paid, IAPs)
- **Privacy:** No personal data collected beyond platform defaults (update if needed)

> This repository is a **sanitized engineering showcase**. It highlights technical approach, architecture, and sample code patterns. Proprietary game data, assets, and store credentials are excluded.

---

## 🧠 Features (High-Level)

- **Classic Chess, Reimagined** — fast pacing, optional modifiers, and dynamic rule sets
- **Variant Modes** — enable/disable special tiles, timers, or board events (configurable)
- **Double-Board Mode** - 
Two synchronized boards with mirrored layout logic, safe-area awareness, and phone optimizations.

- **Tetris-Style Overboard Groups** - 
Piece formations spawn off the board; you slide/rotate and drop them like Tetris, creating new tactical positions and attack surfaces.

- **Dash Mode / Fast Chess** - 
Speed-focused rules, skip/miss logic, and on-board prompts to keep matches dynamic.
- **Cross-Platform Engine** — shared C++ core with platform bridges
- **Tuned UX** — touch-first interactions, haptics (device-dependent), smooth animations
- **Offline Play** — vs AI or local 2P (update if online modes are included)

> Note: Exact gameplay modifiers/rules are configurable and may vary per build. This repo does not include game assets.

---

## 🛠️ Role & Responsibilities

**C++ Game Developer**

- Built a cross-platform chess-based game on the custom **Mangl** engine
- Shipped production builds to **App Store** and **Play Market**
- Implemented core gameplay loop, turn logic, state sync, and UI flows
- Owned profiling, performance tuning, and device compatibility
- Collaborated on content pipeline & release process

**Technologies & Tools:**  
C++, Custom Game Engine (Mangl), OOP, Cross-Platform Deployment, Xcode, Android Studio, CMake/Gradle (as applicable)

---

## 🧰 Tech Stack

- **Engine:** Mangl (custom C++ engine)
- **Language:** C++17/20 (OOP, RAII, STL)
- **Build:** CMake / Gradle / Xcode projects (choose what you actually used)
- **Platforms:** iOS, Android
- **Scripting/Data:** JSON/INI for config (if applicable)
- **CI/CD:** (add if used) Fastlane, GitHub Actions, etc.


