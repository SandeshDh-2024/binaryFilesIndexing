Date: 4/28/2026
Course: Advanced Data Structures
Assignment: A6 – Gene Records Indexing

Description

This project implements indexing and record management over a binary file of gene sample records. The provided input `samples.bin` contains 500,000 fixed-size records (struct `Sample`). The program sorts the records by `speciesCode`, writes a sorted file `sorted_samples.bin`, builds an index to support efficient per-species random access, and exposes operations to display, update, delete (mark), and print ranges of records.

Key behaviors implemented

- Read `samples.bin` into memory and sort records by `speciesCode` (stable counting sort).
- Write sorted records to `sorted_samples.bin`.
- Build `indexArray` containing the starting offset for each species in the sorted file.
- Support operations: display researcher name, update researcher name, mark record deleted, and print a range of records for a species.
- Use `MyException` for controlled error reporting on invalid inputs or ranges.

Files
geneBank.h
geneBank.cpp
customErrorClass.h
customErrorClass.cpp
mainSamples.cpp
samples.bin (input binary, do not modify)
A6.pdf (assignment sheet)
Makefile

Program experiments and runtime notes

- The program reads `samples.bin` (fixed record size), builds an in-memory array for sorting and indexing, and writes `sorted_samples.bin` for subsequent random-access operations.
- Deletions are implemented as in-place marks: deleted records have `sampleID = -1` and an empty researcher string, avoiding expensive file rewrites.
- The implementation is optimized for the assignment (5 species codes) using counting sort, which is stable and O(n).
- During development, an optimized build with `-O2` exhibited a SIGSEGV due to undefined behaviour sensitivity; the unoptimized build (`-O0`) runs reliably. If you plan to compile with optimizations, consider using sanitizers to locate UB:

Correctness and Edge Cases

- Validates offsets and ranges before reading/writing to avoid out-of-bounds access.
- Treats records with `sampleID == -1` as deleted and skips them when printing or displaying.
- Uses safe string copy for researcher names limited by `MAX_RESEARCHER_NAME`.
- Throws `MyException` for invalid user inputs (invalid species code or offset range).

Functionality Verification

- Verified reading, sorting, indexing, display, update, delete (mark), and printing ranges on the provided `samples.bin` dataset.
- The program reaches an interactive menu after startup; operations perform on `sorted_samples.bin` created at startup.

Running the Program

Build using the provided Makefile or compile directly.

Using Makefile
	make
	./geneRecords samples.bin

Notes
- Do not modify `samples.bin` directly; the program writes `sorted_samples.bin` and operates on that file for updates and deletions.
- The program is interactive — enter `0` at the menu to exit.
