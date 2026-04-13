# Smart Elective Recommendation System

A production-quality C++ decision-support system that recommends academic
electives to students based on multi-dimensional profiling — aptitude quiz
results, self-rated skills, and declared interest areas.

---

## Table of Contents

1. [System Overview](#system-overview)
2. [Build Instructions](#build-instructions)
3. [Running the Application](#running-the-application)
4. [Data File Format](#data-file-format)
5. [Project Structure](#project-structure)
6. [Architecture & Design Choices](#architecture--design-choices)
7. [Extending the System](#extending-the-system)
---
## System Overview

Traditional elective selection is often ad hoc. This system replaces that
with a structured, reproducible scoring model that factors in three
independent dimensions:

| Dimension        | Weight | Source                         |
|------------------|--------|--------------------------------|
| Aptitude         | 45 %   | Quiz (logical / technical / creative) |
| Skills           | 35 %   | Student self-assessment (1–5)  |
| Interest match   | 20 %   | Student interest declarations  |

The system runs a randomised aptitude quiz (loaded from file), collects a
self-assessed skill profile, records interest tags, then ranks every
configured elective by composite score and presents the top five.

---

## Build Instructions

### Prerequisites

- A C++17-compliant compiler (GCC 7+, Clang 5+, MSVC 2017+)
- GNU Make (optional but shown below)

### Single-command build

```bash
mkdir -p build
g++ -std=c++17 src/*.cpp -Iinclude -o build/app
```

### With warnings enabled (recommended during development)

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic src/*.cpp -Iinclude -o build/app
```

### Verifying the build

```bash
./build/app --help    # displays usage hint
./build/app           # runs with default data paths
```

---

## Running the Application

```bash
# From the project root directory
./build/app

# Override data file paths (optional)
./build/app path/to/questions.txt path/to/electives.txt
```

The application walks the student through four interactive steps:

1. **Registration** — enter your name
2. **Aptitude Quiz** — answer questions drawn from `questions.txt`
3. **Skill Self-Assessment** — rate eight core skills on a 1–5 scale
4. **Interest Declaration** — select applicable interest areas

It then displays a full student profile and the top-5 ranked electives.

---

## Data File Format

### questions.txt

Each question is a block of key-value lines separated by a blank line.
Lines beginning with `#` are comments.

```
CATEGORY:<LOGICAL|TECHNICAL|CREATIVE>
TEXT:<question text>
OPT:<option text>
OPT:<option text>
OPT:<option text>
OPT:<option text>
ANS:<1-indexed correct answer>
```

**Example:**

```
CATEGORY:LOGICAL
TEXT:Which number does not belong: 2, 3, 5, 7, 9, 11, 13?
OPT:3
OPT:7
OPT:9
OPT:11
ANS:3
```

Malformed blocks are skipped with a warning; the system does not crash.

---

### electives.txt

Each elective is a block separated by blank lines.

```
NAME:<elective name>
DESC:<one-line description>
WEIGHT:<LOGICAL|TECHNICAL|CREATIVE>:<float>
SKILL:<skill name>:<min required level 1-5>
INTEREST:<interest tag>
```

`WEIGHT` lines define how strongly each aptitude category contributes to the
match. `SKILL` lines list what the elective demands. `INTEREST` lines list
discoverable tags.

---

## Project Structure

```
SmartElective/
├── include/
│   ├── models.h          # Shared data types (Question, Elective, etc.)
│   ├── student.h         # Student profile class
│   ├── quiz.h            # Quiz engine interface
│   ├── engine.h          # Recommendation engine interface
│   └── data_loader.h     # File-based data loading interface
├── src/
│   ├── main.cpp          # Entry point + presentation layer (all I/O)
│   ├── student.cpp       # Student implementation
│   ├── quiz.cpp          # Quiz engine implementation
│   ├── engine.cpp        # Scoring & ranking implementation
│   └── data_loader.cpp   # File parsing implementation
├── data/
│   ├── questions.txt     # Question bank (21 sample questions)
│   └── electives.txt     # Elective definitions (10 electives)
├── build/                # Compiled binaries (created at build time)
└── README.md
```

---

## Architecture & Design Choices

See `TECHNICAL.md` for the full write-up. In brief:

- **Layered architecture**: presentation (`main.cpp`) → domain
  (`student`, `quiz`, `engine`) → infrastructure (`data_loader`)
- **Single Responsibility**: each class does exactly one thing
- **No global state**: all dependencies are injected via constructors
- **Const-correctness**: all read-only methods marked `const`
- **Namespace isolation**: all symbols live in `SmartElective::`
- **Extensible scoring**: `EngineWeights` struct allows weight tuning
  without touching engine logic

---

## Extending the System

| Future Feature          | Extension Point                                |
|-------------------------|------------------------------------------------|
| Peer similarity         | Add a `PeerIndex` class; inject into engine   |
| What-if simulation      | Expose `scoreAptitude/scoreSkills` as public  |
| ML-based recommendations| Replace `RecommendationEngine` implementation |
| GUI front-end           | Move `main.cpp` I/O into a separate adapter   |
| More electives/questions| Edit the data files only — no code changes    |
