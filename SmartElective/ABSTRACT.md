# Abstract

## Smart Elective Recommendation System

Academic elective selection is a high-stakes decision that most students
approach with limited information, relying on word-of-mouth or course
descriptions alone. This project presents a console-based decision-support
system implemented in standard C++17 that recommends academic electives
through multi-dimensional student profiling.

The system departs from mark-centric approaches by evaluating students
across three orthogonal axes: **aptitude** (measured via a randomised
question-bank quiz spanning logical reasoning, technical proficiency, and
creative thinking), **self-assessed skills** (eight domain-relevant
competencies rated on a five-point scale), and **declared interest areas**
(selected from a curated taxonomy). These dimensions are combined through a
configurable weighted model — defaulting to 45 % aptitude, 35 % skills, and
20 % interest — to produce a normalised composite score for each available
elective.

The architecture follows a strict layered decomposition: a presentation
layer handles all console I/O; a domain layer encapsulates quiz
administration, student profiling, and scoring logic; and an infrastructure
layer isolates all file-based data loading. Questions and elective
definitions are loaded entirely from external text files at runtime,
enabling the knowledge base to be extended without recompilation. Malformed
data records are detected and skipped gracefully, and all user input is
validated before use.

The system is designed with extensibility explicitly in mind. The scoring
engine exposes tunable weight constants, the elective catalogue is fully
data-driven, and the separation between interfaces and implementations
allows any layer — including the scoring algorithm — to be replaced
independently. Future directions include peer-similarity matching,
what-if simulation (re-scoring after hypothetical skill improvements), and
integration with a machine-learning backend while preserving the existing
interface contracts.

**Keywords:** decision-support system, academic recommendation, aptitude
profiling, weighted scoring model, C++17, layered architecture,
data-driven configuration
