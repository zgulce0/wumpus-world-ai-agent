# Wumpus World – Text-Based Game (C / C++)

## 🇬🇧 Description
This project is a text-based implementation of the classic **Wumpus World** problem from Artificial Intelligence.
It is written in C-style and compiled using a C++ compiler (Dev-C++).
The project focuses on reasoning, perception, and decision-making rather than graphics.

The player explores a 4x4 cave, avoids deadly pits and the Wumpus, collects gold, and safely returns to the starting position.

---

## 🇹🇷 Açıklama
Bu proje, Yapay Zeka derslerinde sıkça kullanılan klasik **Wumpus World** probleminin metin tabanlı bir uygulamasıdır.
Kod C tarzında yazılmıştır ve Dev-C++ ortamında `.cpp` uzantısı ile derlenmektedir.
Görsellikten ziyade algı, mantık yürütme ve karar verme süreçlerine odaklanır.

Oyuncu 4x4 boyutundaki bir mağarada hareket eder, çukurlardan ve Wumpus’tan kaçınır, altını alır ve başlangıç noktasına güvenle dönmeye çalışır.

---

## 🎮 Game Features
- 4x4 cave environment
- Random placement of:
  - Wumpus
  - Pits
  - Gold
- Sensory feedback system:
  - Breeze near pits
  - Smell near the Wumpus
  - Shine when gold is in the same room
- One arrow to kill the Wumpus
- Win and lose conditions
- Fully text-based interface

---

## 🕹️ Controls
| Key | Action |
|---|---|
| W | Move Up |
| S | Move Down |
| A | Move Left |
| D | Move Right |
| G | Pick up gold |
| O | Shoot arrow |
| Q | Quit game |

---

## 🧪 How to Compile and Run

### Using Dev-C++
- Open the project or `.cpp` file in Dev-C++
- Compile & Run (F11)

### Using GCC (optional)
```bash
g++ wumpus.cpp -o wumpus
./wumpus
