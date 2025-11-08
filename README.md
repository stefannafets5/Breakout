# **Spacecraft Editor + Breakout Game**  
[![C++](https://img.shields.io/badge/C++-00599C.svg?style=flat&logo=c%2B%2B)](https://isocpp.org/)
[![GFX Framework](https://img.shields.io/badge/Framework-GFXC-4B8BBE.svg)](https://github.com/UPB-Graphics/Framework-EGC)
[![License](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)

> A **drag-and-drop spacecraft editor** integrated into a **classic Breakout game**.  
> The player designs a connected spaceship (max 10 blocks) using a grid-based editor. The resulting ship becomes the **paddle** in a multi-layered, color-coded brick-breaking game with upgrades, animations, and camera shake.

---

## **Table of Contents**
- [Overview](#overview)
- [Features](#features)
- [Editor Mechanics](#editor-mechanics)
- [Gameplay Mechanics](#gameplay-mechanics)
- [Constraints & Validation](#constraints--validation)
- [Controls](#controls)
- [Installation](#installation)
- [Project Structure](#project-structure)
- [Implemented Features](#implemented-features)
- [Bonus Features](#bonus-features)
- [Screenshots](#screenshots)
- [Contributing](#contributing)
- [License](#license)
- [Copyright](#copyright)

---

## **Overview**

This project combines:
1. A **visual drag-and-drop editor** for building a spaceship using 1×1 blocks on a grid.
2. A **Breakout-style game** where the designed ship is used as the paddle to destroy colored bricks.

Built using **C++** and the **GFX Framework (EGC)** with OpenGL rendering.

---

## **Features**

| Feature | Description |
|-------|-----------|
| **Drag & Drop Editor** | Click and drag solid blocks from the left panel to build on the 5×5+ grid |
| **Block Limit Indicator** | Green squares show remaining blocks (max 10) |
| **Start Button** | Green when ship is valid, red otherwise |
| **Connectivity Check** | BFS ensures all blocks are orthogonally connected |
| **Dynamic Paddle** | Ship shape and size determine paddle size in-game |
| **Multi-Layer Bricks** | 5 colors (Purple to Blue), harder bricks require multiple hits |
| **Double Damage Upgrade** | Destroys brick in front and behind |
| **Brick Break Animation** | Shrinking effect + camera shake |
| **UI Overlay** | Score, lives, bricks left, win/lose screens |
| **Shop System** | Buy upgrades with score |

---

## **Editor Mechanics**

- **Left Panel**: Click the solid block to start dragging.
- **Grid**: Drop blocks into empty cells.
- **Right-click**: Remove a placed block.
- **Top-right bar**: Shows remaining blocks.
- **Start Button**: Validates ship to green if valid.

---

## **Gameplay Mechanics**

- **Paddle** = Your designed spaceship (scaled to fit blocks).
- **Ball** starts on top of paddle. Press `SPACE` to launch.
- **Bricks** arranged in 6×12 grid, 5 layers (Purple to Blue).
- **Collision**:
  - Ball reverses direction on paddle/brick/wall.
  - Hitting paddle edge to angle-based bounce (like Pong).
- **Scoring**:
  - Blue: +10 | Yellow/Orange/Gray: +6 | Purple: +3

---

## **Constraints & Validation**

Before starting the game:
- At least **1 block**
- Maximum **10 blocks**
- All blocks must be **orthogonally connected** (BFS check)
- Start button: **Green** = valid | **Red** = invalid

---

## **Controls**

| Key / Action | Function |
|------------|---------|
| `Left Arrow` / `Right Arrow` | Move paddle |
| `SPACE` | Launch ball |
| `R` | Restart after Game Over |
| `E` | Return to editor (during gameplay, if ball is moving upward) |
| `Left Click` | Drag block / Click Start / Buy upgrade |
| `Right Click` | Remove block from grid |

---

## **Installation**

### Prerequisites
- Windows / Visual Studio
- [GFX Framework (EGC)](https://github.com/UPB-Graphics/Framework-EGC)
- OpenGL + GLM