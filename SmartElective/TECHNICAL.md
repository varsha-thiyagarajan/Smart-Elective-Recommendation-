# Technical Explanation
## Smart Elective Recommendation System

---

## 1. Architecture Overview

The system follows a **strict three-layer architecture**. Each layer has a
single, well-defined responsibility and communicates only with its immediate
neighbour — never skipping layers.

```
┌──────────────────────────────────────────────────────┐
│              PRESENTATION LAYER                       │
│  main.cpp — console I/O, user interaction,           │
│  result display. Contains zero business logic.        │
└────────────────────┬─────────────────────────────────┘
                     │ calls
┌────────────────────▼─────────────────────────────────┐
│              DOMAIN LAYER                             │
│  quiz.cpp     — quiz administration                   │
│  student.cpp  — profile management                   │
│  engine.cpp   — scoring and ranking                  │
└────────────────────┬─────────────────────────────────┘
                     │ calls
┌────────────────────▼─────────────────────────────────┐
│           INFRASTRUCTURE LAYER                        │
│  data_loader.cpp — file parsing, data hydration      │
└──────────────────────────────────────────────────────┘
```

The domain layer has no knowledge of where data comes from (files, network,
database) and no knowledge of how results are displayed (console, GUI, JSON
API). This makes every layer independently testable and replaceable.

---

## 2. Module Responsibilities

### 2.1 models.h — Shared Data Contracts

All cross-module data types live in one header. This avoids circular
dependencies and provides a single source of truth for the shape of every
entity the system exchanges.

Key types:

| Type                 | Purpose                                                   |
|----------------------|-----------------------------------------------------------|
| `Category` (enum)    | Aptitude dimension tag — LOGICAL, TECHNICAL, CREATIVE    |
| `Question`           | A single quiz item with options and correct answer index |
| `Elective`           | An academic elective with weight profile and requirements |
| `AptitudeResult`     | Structured quiz output; carries raw + normalised scores  |
| `RecommendationEntry`| A scored elective with per-dimension contribution data   |

The `AptitudeResult` struct deliberately separates raw scores from
normalised ones. The quiz engine produces the raw form; normalisation
happens inside the engine so the student class stays presentation-neutral.

---

### 2.2 DataLoader — Infrastructure Layer

`DataLoader` is a stateless utility class (all static methods). It owns all
file-parsing logic so no other class ever touches `ifstream` or
`stringstream`.

**Parsing strategy:**

Both `questions.txt` and `electives.txt` use the same block-based format:
records are separated by blank lines; fields are `KEY:VALUE` pairs. The
loader reads the file line-by-line, accumulates lines into a `std::string`
block, then calls a private parser when it encounters a blank line.

```
line loop
  ├── comment line ('#') → skip
  ├── blank line         → flush block to parser, reset block
  └── non-blank line     → append to current block
end of file              → flush final block
```

The block-level parsers (`parseQuestion`, `parseElective`) use
`std::istringstream` to re-process the accumulated block. They are designed
to be **fault-tolerant**: any single malformed field is skipped with a
warning, but the rest of the block continues parsing. A block is only
rejected if mandatory fields (NAME, CATEGORY, TEXT, ANS) are absent.

This design means the data file can be edited freely — including adding
comments, reordering fields, or adding new `WEIGHT`/`SKILL`/`INTEREST`
lines — without touching any C++ code.

**Error policy:**

- Fatal (file unreadable, zero valid records) → `std::runtime_error` thrown
  to caller (`main.cpp` catches and exits cleanly).
- Non-fatal (single malformed block) → `std::cerr` warning, block skipped,
  parsing continues.

---

### 2.3 QuizEngine — Domain Layer

`QuizEngine` is constructed with a `std::vector<Question>` and is
responsible for one thing: administering the quiz and returning a structured
`AptitudeResult`. It has no knowledge of files, students, or electives.

**Design decisions:**

- **Question randomisation** uses `std::shuffle` seeded from
  `std::chrono::steady_clock`, giving a different order on every run while
  remaining deterministic for a fixed seed (useful for testing).
- **Input validation** in `promptAnswer` loops until the user provides a
  valid integer in range. It handles EOF gracefully (automated piped input
  in tests) by returning a default.
- **Return type** is `AptitudeResult`, not `void`. The quiz engine never
  mutates a `Student` directly — it produces a value that `main.cpp` then
  passes to `student.setAptitudeResult()`. This keeps the data flow
  explicit and one-directional.

---

### 2.4 Student — Domain Layer

`Student` is a plain-data class with controlled mutation. Its primary
responsibility is storing a student's profile in a consistent state.

**Key decisions:**

- `setSkillRating` clamps the input to [1, 5]. No other module needs to
  worry about out-of-range skill values.
- `addInterest` deduplicates automatically — calling it twice with the same
  interest has no effect.
- `setAptitudeResult` stores both raw scores and normalised floats. The raw
  scores are displayed to the student ("6/7 Logical"); the normalised floats
  are used internally by the engine.
- `RecommendationEngine` is declared a `friend` so it can read the private
  `m_aptitudeNorm` map without exposing it publicly. This keeps the public
  interface clean while still allowing efficient direct access.

---

### 2.5 RecommendationEngine — Domain Layer

This is the system's core algorithm. It is constructed with a list of
electives and a weight configuration, then can be called repeatedly for
different students with no side effects.

**Scoring formula:**

```
totalScore =
    weights.aptitude * scoreAptitude(student, elective)
  + weights.skill    * scoreSkills(student, elective)
  + weights.interest * scoreInterest(student, elective)
```

Each sub-function returns a value in **[0, 1]**. The final total is also
clamped to [0, 1].

**scoreAptitude:**

Computes a weighted dot product of the student's normalised aptitude scores
against the elective's `weightProfile`. The result is divided by the sum of
weights so electives with fewer category weights are not penalised.

```
aptitudeScore = Σ(elective.weight[c] * student.normScore[c])
              / Σ(elective.weight[c])
```

**scoreSkills:**

For each skill the elective requires, the student's rating is divided by
the required level (capped at 1.0). The average across all required skills
is the final skill score.

```
skillScore = mean( min(1.0, studentRating[s] / required[s])
                   for each required skill s )
```

If the elective has no skill requirements, a neutral score of 0.5 is
returned — the elective is neither rewarded nor penalised.

**scoreInterest:**

The fraction of the elective's `relatedInterests` tags that the student
declared as interests.

```
interestScore = |student.interests ∩ elective.interests|
              / |elective.interests|
```

**Ranking:**

Results are stored in a `std::vector<RecommendationEntry>` and sorted with
`std::sort` using a lambda that compares `totalScore` in descending order.
`topN()` is a thin wrapper that slices the first N elements.

**EngineWeights struct:**

The three weights (aptitude, skill, interest) are a separate struct with
sensible defaults. They can be overridden at construction time, making it
trivial to experiment with weight configurations or expose them as
configuration parameters in the future.

---

## 3. Design Principles Applied

### Single Responsibility Principle
Each class/file has exactly one reason to change:
- `DataLoader` changes only if the file format changes.
- `QuizEngine` changes only if quiz administration logic changes.
- `RecommendationEngine` changes only if the scoring algorithm changes.
- `main.cpp` changes only if the user interaction flow changes.

### Open/Closed Principle
The elective catalogue and question bank are entirely data-driven. Adding
new electives or questions requires no code changes. The `EngineWeights`
struct allows the scoring policy to be adjusted without modifying engine
logic.

### Dependency Inversion (practical form)
`main.cpp` constructs concrete objects and passes them into dependent
classes. The domain layer (`RecommendationEngine`, `QuizEngine`) depends on
data types (`Student`, `std::vector<Question>`), not on concrete I/O classes.

### Const-Correctness
All observer methods on `Student`, `QuizEngine`, and `RecommendationEngine`
are marked `const`. Private helper functions that do not mutate state are
also `const`. This makes the intent of every function clear at the signature
level.

### Namespace Isolation
All symbols live under `SmartElective::`. The anonymous namespace in
`main.cpp` contains purely local helpers, preventing them from leaking into
any other translation unit.

---

## 4. Data Flow Summary

```
questions.txt ──► DataLoader::loadQuestions() ──► vector<Question>
                                                        │
                                                  QuizEngine(questions)
                                                        │
                                                   quiz.run()
                                                        │
                                                  AptitudeResult
                                                        │
                                            student.setAptitudeResult()
                                                        │
electives.txt ──► DataLoader::loadElectives() ──► vector<Elective>
                                                        │
                                           RecommendationEngine(electives)
                                                        │
                                            engine.topN(student, 5)
                                                        │
                                      vector<RecommendationEntry> (sorted)
                                                        │
                                           printRecommendations() [main.cpp]
```

---

## 5. Error Handling Strategy

| Scenario                         | Response                                  |
|----------------------------------|-------------------------------------------|
| Data file not found              | `runtime_error` → clean exit with message |
| Malformed question/elective block| Warning to stderr, block skipped          |
| Invalid quiz answer input        | Re-prompt in a loop                       |
| EOF during quiz input            | Return default (0), quiz continues        |
| Empty question bank              | `runtime_error` → clean exit              |
| Skill rating out of range        | Clamped to [1, 5] silently                |
| Unknown interest index selected  | Silently ignored                          |

---

## 6. Extensibility Roadmap

### Peer Similarity
Add a `PeerDatabase` class that stores past `RecommendationEntry` vectors.
Inject it into `RecommendationEngine` and add a `scorePeerSimilarity`
function. The weight struct gets a fourth field. No existing code changes.

### What-If Simulation
Expose `scoreSkills`, `scoreAptitude`, `scoreInterest` as `public` in the
engine. Add a `simulate(Student copy, const std::string& skill, int newRating)`
function in a thin `Simulator` wrapper that creates a modified copy and
re-runs `recommend()`.

### Machine Learning Backend
Define a `ScoringStrategy` abstract base class with a virtual `score()`
method. `RecommendationEngine` depends on the interface. The current
weighted model becomes `WeightedScoringStrategy`; an ML model becomes
`MLScoringStrategy`. Swap at construction time with no other changes.
