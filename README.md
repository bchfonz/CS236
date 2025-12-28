## CS236 — 2022-2023 (Winter) — Labs & Projects Overview

This repository contains student work for a CS236 class across several labs and projects. Each folder corresponds to a lab or multi-part project. The purpose of this README is to give a quick overview of what each folder contains and a short explanation of the role of the main source files.

Files/folders described below are those attached with the assignment. If you want extra detail (for example doc comments or sample outputs embedded from tests), tell me which folder and I can expand this README.

---

## Repository layout (top-level)

- `input.cpp`, `main.cpp` (top-level): miscellaneous or small test drivers that may have been used while developing projects.

- `Lab1/` — Lexical analysis / scanner lab (tokenization)
- `lab3/` — Relational data structures lab (Relation / Scheme / Tuple)
- `proj2/` — Datalog parsing & representation (Parser, Predicates, Rules)
- `proj3/` — Datalog interpreter: Database + Interpreter
- `proj4/` — Extended Datalog interpreter / refinements of project3
- `proj5/` — Final project: Graph and additional algorithms

Each of the above folders typically contains headers for the types implemented, a `main.cpp` test driver, `run-tests.sh`, and a `projectX-passoff/` directory with sample inputs/answers used by the course.

---

## Lab 1 (folder: `Lab1/`)

Goal: implement a lexical scanner (tokenizer) used as the front-end for later parsing tasks. Typical course flow: produce tokens from input source text and write small drivers/tests to exercise tokenization.

Key files:

- `Scanner.h` — Scanner class declaration. Tokenizes input streams into tokens for the parser.
- `Token.h` — Token class / enum definitions and helpers. Represents token kinds, lexemes, and possibly line/column info.
- `main.cpp` — Test harness or driver program that runs the scanner on sample inputs and prints tokens or results.
- `run-tests.sh` — Script to run the included test cases in `project1-passoff/` or `project1-tests/`.
- `project1/`, `project1 2/`, `project1-passoff/`, `project1-tests/` — Sets of test inputs and expected outputs used by the instructor to grade/pass off Lab 1.

What was accomplished:

- Implemented a scanner that reads input files and emits a sequence of tokens defined in `Token.h`.
- Wrote tests and expected outputs for validation against the project's grading scripts.

---

## Lab 3 (folder: `lab3/`)

Goal: implement basic relational data structures: Scheme, Tuple, Relation — the building blocks used for later Datalog projects.

Key files:

- `Scheme.h` — Representation of a relation schema (column names / attributes).
- `Tuple.h` — Representation of a single data row/value sequence for a relation.
- `Relation.h` — Higher-level relation class: stores scheme and set of tuples and implements relational operations (insert, join, project, select, etc.).
- `main.cpp` — Small driver/test harness demonstrating the above structures.

What was accomplished:

- Implemented foundational relational types used in Datalog interpreter projects: schema, tuples, and relations.
- Built and tested basic relational operations that will be reused by later project interpreters.

---

## Project 2 (folder: `proj2/`)

Goal: build the front-end for a Datalog-like language: scanner + parser + in-memory representation of Datalog constructs (parameters, predicates, rules, and the program container).

Key files:

- `Scanner.h`, `Token.h` — Lexical scanner and token definitions (re-used or refined from Lab 1).
- `Parser.h` — Parser for the Datalog grammar; converts token stream into AST-like structures.
- `DatalogProgram.h` — Container for parsed program pieces: schemes, facts, queries, rules.
- `Parameter.h` — Representation for parameters used in predicates (constants or identifiers).
- `Predicate.h` — Representation of a predicate: name + list of parameters.
- `Rule.h` — Representation of rules (head predicate and body predicates).
- `main.cpp` — Driver that runs the parser on inputs and prints/validates the parsed structure.
- `run-tests.sh` and `project2-passoff/` — Test harness and passoff inputs/expected outputs used for grading.

What was accomplished:

- Implemented a parser that reads a token stream and builds in-memory Datalog program objects.
- Implemented data structures to represent parameters, predicates, and rules suitable for later interpretation.

---

## Project 3 (folder: `proj3/`)

Goal: implement a Datalog interpreter layer that can load the parsed Datalog program into an in-memory database (relations) and execute queries and rule evaluation to derive facts.

Key files:

- `Database.h` — Represents the set of relations (named tables) and provides mechanisms to add relations/facts and query them.
- `Interpreter.h` — The interpreter that takes a `DatalogProgram` and evaluates rules/queries using relational algebra (select, project, join, etc.).
- `DatalogProgram.h` — Parsed program container (from Project 2) reused here.
- `Relation.h`, `Tuple.h`, `Scheme.h` — Relational building blocks used by the interpreter.
- `main.cpp` — Driver that runs the interpreter on provided program inputs and prints results.
- `run-tests.sh` and `project3-passoff/` — Test harness and instructor passoff cases.

What was accomplished:

- Implemented an interpreter for Datalog programs: constructing initial relations from facts, applying rules to compute inferred facts, and answering queries.
- Reused the relational types from Lab 3 to perform relational operations and evaluation.

---

## Project 4 (folder: `proj4/`)

Goal: extend or refine the Datalog interpreter with improvements (performance, correctness, or additional features) compared to Project 3. Many course sequences use project 4 to add optimizations or additional output formatting.

Key files:

- `Database.h`, `Interpreter.h`, `DatalogProgram.h` — Refined versions continued from Project 3.
- `Relation.h`, `Tuple.h`, `Scheme.h` — Core relational types.
- `main.cpp` — Driver for the updated interpreter.
- `run-tests.sh` and `project4-passoff/` — Tests and passoff cases to validate the updated interpreter.

What was accomplished:

- Brought the interpreter to a more complete state by implementing required features for the course passoff tests.
- Likely improvements to rule evaluation, output format, or additional correctness checks compared to Project 3.

---

## Project 5 (folder: `proj5/`)

Goal: final project that builds on earlier work and adds graph algorithms or more advanced evaluation (for example building a dependency graph of rules or computing strongly connected components). The presence of `Graph.h` and `Node.h` indicates graph structure implementations.

Key files:

- `Graph.h`, `Node.h` — Graph data structure and node representation used to model dependencies or perform graph algorithms.
- `Database.h`, `DatalogProgram.h`, `Interpreter.h`, `Relation.h`, etc. — Continued Datalog infrastructure integrated with graph/code to support advanced features.
- `main.cpp` and `lab5/` — Drivers and additional lab material.
- `run-tests.sh` and `project5-passoff/` — Test harness and passoff inputs for grading.

What was accomplished:

- Implemented graph-related structures and algorithms (e.g., building rule dependency graphs, computing order of evaluation, SCC identification) to support the interpreter.
- Integrated graph analysis with Datalog evaluation to meet the course's final project requirements.

---

## How to find tests / passoff inputs

Each project folder includes a `projectX-passoff/` folder. Inside are subfolders (20, 40, 60, 80, 100) with input/output samples and expected answer files used by the instructor's automated tests. Use `run-tests.sh` at the top of a project folder to exercise the included test set.

Example (from macOS zsh):

```bash
cd "./proj3"
./run-tests.sh
```

If `run-tests.sh` is not executable, make it executable with `chmod +x run-tests.sh` then run it.

---

## Notes & next steps

- If you want, I can expand any project section to include: a file-by-file detailed description with public API (classes/methods) extracted from the headers.
- I can also generate a short developer guide for how to build and run each project (compiler flags used when these were built, common runtime options, or sample commands for test files).
- If you want the README to include sample outputs or to be tailored for a GitHub repo (badges, license, build status), tell me which additions you prefer.

---

If you'd like me to continue, choose one of the options above and I'll update the README or add supporting docs.
