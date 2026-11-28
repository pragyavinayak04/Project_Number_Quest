# Number Quest – Guess the Secret Number

**FOCP-I (C Programming) Mini Project** – a console-based number-guessing game written in C.

## Team Information

| Name | Roll No. | Section | Contribution |
|------|----------|---------|--------------|
| Pragya Vinayak | 26CSU087 | C | Coding, testing and documentation |
| Anica Arora | 26CSU119 | C | Coding, testing and documentation |
| Yashit Soni | 26CSU101 | C |  | Coding, testing and documentation |

## Description

The computer picks a secret random number based on the difficulty level you choose. You type your guesses and,
after every wrong guess, the game tells you whether the guess was **too high** or **too low** and shows the range
in which the number can still be. Find the number before your attempts run out to earn points. You can play as many
rounds as you like from the menu and check your total score for the session.

## Features

- Attractive title banner and menu-driven interface (Play Game, Instructions, View Session Score, Exit)
- Three difficulty levels (see table below)
- Random secret number for every round (`rand()` seeded with `time()`)
- Higher / lower hints after each guess, plus the remaining possible range
- Attempt counter (attempts used and attempts left)
- Score based on difficulty and remaining attempts
- Session score tracking: rounds played / won / lost, best round, total score
- Input validation for letters and symbols, numbers outside the range and wrong menu choices
  (an invalid entry does **not** use up an attempt)
- Play multiple rounds by returning to the main menu
- Written with user-defined functions, loops, conditional statements, `switch-case` and random number generation

## Difficulty Levels

| Level | Number range | Attempts | Points multiplier |
|-------|--------------|----------|-------------------|
| Easy | 1 – 50 | 10 | × 10 |
| Medium | 1 – 100 | 7 | × 20 |
| Hard | 1 – 500 | 8 | × 30 |

**Score of a won round = (attempts left + 1) × points multiplier.** A lost round scores 0.
Example: winning on Medium with 4 attempts left gives (4 + 1) × 20 = 100 points.

## How to Compile

A GCC compiler is required (on Windows, install MinGW or use Git Bash / WSL).

```
gcc -Wall Number_Quest.c -o number_quest
```

The program compiles without any warnings.

## How to Run

```
./number_quest
```

On Windows (Command Prompt / PowerShell): `number_quest.exe`

## Project Structure

```
Project_Number_Quest/
├── Number_Quest.c                 # complete source code
├── README.md
├── screenshots/
│   ├── menu.png                   # title banner and main menu
│   ├── gameplay.png               # gameplay with invalid input and higher/lower hints
│   └── result.png                 # win result with score, and session score screen
└── docs/
    ├── Mini_Project_Documentation.docx
    └── Mini_Project_Documentation.pdf
```

## Screenshots

The screenshots show real console output captured from the compiled program.

| Main menu | Gameplay | Result |
|-----------|----------|--------|
| ![Menu](screenshots/menu.png) | ![Gameplay](screenshots/gameplay.png) | ![Result](screenshots/result.png) |

## Documentation

The completed project documentation is in the `docs/` folder (DOCX and PDF).
GitHub repository link: *pending – to be added after the repository is created.*
