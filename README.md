# Bridge Hand Analyzer 🃏

C program that analyzes Bridge card hands and suggests opening bids
based on standard Bridge conventions.

## Features

- Read multiple hands from stdin or file
- Display hand organized by suit (Spades, Hearts, Diamonds, Clubs)
- Calculate **HCP** (High Card Points): A=4, K=3, Q=2, J=1
- Calculate **distribution (length) points**
- Detect balanced vs unbalanced hand distributions
- Suggest opening bid based on point count and distribution
- Save formatted hands to output file

## Compile & Run

```bash
gcc main.c -o bridge
./bridge
```

## Commands

| Command | Description |
|---------|-------------|
| `i` | Read hands from stdin |
| `s <n>` | Print hand number n |
| `r <n>` | Show opening bid suggestion for hand n |
| `p <n>` | Show HCP and total points for hand n |
| `d <n>` | Check if hand n is balanced |
| `q` | Quit |

## Input Format

Each hand contains 13 cards. Each card is represented as two characters:
- First character: rank (`A`, `K`, `Q`, `J`, `T`, `9`, ... , `2`)
- Second character: suit (`S`=Spades, `H`=Hearts, `D`=Diamonds, `C`=Clubs)

Example input:

1
AS KS QH JD TC 9C 8H 7D 6S 5H 4C 3D 2C

## Bidding Logic

| Condition | Response |
|-----------|----------|
| <13 total points, balanced | PASS |
| 15–17 HCP, balanced | 1NT |
| 20–21 HCP, balanced | 2NT |
| 22+ HCP | 2 CLUBS |
| 5+ Spades | 1 SPADES |
| 5+ Hearts | 1 HEARTS |
| 4+ Diamonds | 1 DIAMONDS |
| Otherwise | 1 CLUBS |

## Technologies

- C (C99)
- Standard I/O & File I/O (`stdio.h`, `stdbool.h`)

## Context

University assignment — Introduction to Programming (2024)
