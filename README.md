# C++ Chess Engine

A desktop chess application developed in 2020 as a university project in Computer and Telecommunications Engineering, featuring a classical AI opponent powered by Minimax and Alpha-Beta Pruning.

## Features

- Interactive graphical interface built with Qt5.
- Minimax algorithm with Alpha-Beta Pruning.
- Heuristic position evaluation using piece-square tables.
- Three difficulty levels (search depths: 3, 5 and 7).
- Multithreaded AI computation using QThread.
- Object-oriented software design.
- Checkmate detection, pawn promotion and game state persistence.
- Sound effects for game events.

## Technology Stack

C++11 · Qt5 · CMake · QThread · OOP · Classical AI

## Build Instructions

Requirements: C++11-compatible compiler, CMake and Qt5 development libraries (Widgets, Multimedia and Print Support).

```bash
cmake -S . -B build
cmake --build build --config Release
```

## Project Background

Originally developed in 2020, this project demonstrates practical skills in algorithm design, artificial intelligence, multithreading and object-oriented programming. The original academic implementation has been preserved.

## Third-Party Assets

- **Chess piece graphics:** Colin M. L. Burnett (2006), via Wikimedia Commons, licensed under [CC BY-SA 3.0](https://creativecommons.org/licenses/by-sa/3.0/).
- **Sound effects:** Original procedurally generated audio, free to use and redistribute.

## Copyright

Copyright © 2020–2026 Fabio Ciamberlano. All Rights Reserved.

The original source code is published for academic and professional portfolio purposes. Unauthorized reuse, modification and redistribution are prohibited, except as permitted by applicable law and GitHub's Terms of Service.

Third-party assets and dependencies remain subject to their respective licenses.
