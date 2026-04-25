# Programming Labs

A collection of C# and C++ lab assignments covering advanced OOP, data structures, algorithms, and file I/O.

---

## Repository Structure

```
.
├── advanced-csharp/
│   ├── Inheritance.cs          # Inheritance, properties & constructor chaining
│   └── ThreadingAndEvents.cs   # Multithreading & events/delegates
├── cpp_genetic_algo/
│   └── main.cpp                # Genetic algorithm for minimum spanning tree
├── lab1/
│   └── Program.cs              # Math expressions, ternary operator, Chinese zodiac
├── lab2/
│   └── Program.cs              # 1D/2D arrays and jagged arrays
├── lab3/
│   ├── Program.cs              # File I/O, string processing, dictionary aggregation
│   ├── input.txt               # Sample input for Task1 (Lorem ipsum sentences)
│   ├── students.txt            # Sample input for Task2 (student grades)
│   └── output.txt              # Expected output for Task2 (subject averages)
├── lab4/
│   └── Program.cs              # Set class with operator overloading
└── README.md
```

---

## Projects

### `advanced-csharp/`

**Inheritance.cs**

Demonstrates C# class inheritance, read-only properties, and constructor chaining via `base()`.

- `Father` — base class with a read-only `Variable` property
- `Son : Father` — derived class that passes `first * second` to the base constructor

**ThreadingAndEvents.cs**

Demonstrates C# multithreading with `Thread`, the publisher/subscriber event pattern, and `delegate`.

- `Generator` — publishes a custom event
- `Subscriber` — subscribes to the event and handles it
- Two threads run concurrently; the event fires after the first thread finishes

---

### `lab1/`

**Topics:** Math functions (`Math.Sin`, `Math.Cos`, `Math.Exp`), rounding, ternary operator, `switch`

**Tasks:**

| Task | Description |
|------|-------------|
| Task1 | Evaluate a trigonometric formula for a given angle α, rounded to 3 decimal places |
| Task2 / Task2_1 | Conditional expression: compute `e^sin(x) + b` if `3b² > a`, with both `if` and ternary variants |
| Task3 | Determine the Chinese zodiac animal for a given year (cycle-safe modulo arithmetic) |

**Note:** `Task3` uses `((year - 1996) % 12 + 12) % 12` to handle years before 1996 correctly.

---

### `lab2/`

**Topics:** Arrays, matrices, jagged arrays, LINQ-free aggregation

**Tasks:**

| Task | Description |
|------|-------------|
| Task1 | Find max negative element and sum up to last positive element in a float array |
| Task2 | Generate 8×8 random int matrix; find symmetric rows; swap first and last rows |
| Task3 | Generate a jagged array (rows of length 5, 3, 8, 4, 6) with random values; print row sums |

`Main()` currently calls `Task3()`. Uncomment the desired task call to run others.

---

### `lab3/`

**Topics:** File I/O (`File.ReadAllText`, `StreamWriter`), string splitting, `Dictionary`

**Tasks:**

| Task | Description |
|------|-------------|
| Task1 | Read `input.txt`, split by `.`, print each sentence with its word count |
| Task2 | Read `students.txt`, search by last name, compute average score per subject, write to `output.txt` |

**Input format for `students.txt`:**
```
LastName Subject Score
Ivanov Statistics 56
Petrov OOP 85
```

**Expected `output.txt`:**
```
statistics : 86
physics : 75
oop : 87
```

**Important:** File paths are resolved relative to the executable directory via `AppDomain.CurrentDomain.BaseDirectory`. Place `students.txt` and `input.txt` alongside the built binary, or configure your IDE to copy them on build.

---

### `lab4/`

**Topics:** Operator overloading, indexers, LINQ (`Union`, `Intersect`, `Except`)

**`Set` class API:**

| Member | Description |
|--------|-------------|
| `Set(int[])` | Construct from an array |
| `ShowSet()` | Print all elements |
| `IndexOf(value)` | Return index of value, or `-1` |
| `Add(value)` | Append an element |
| `set[i]` | Indexer (get/set) |
| `set1 + set2` | Union |
| `set1 * set2` | Intersection |
| `set1 / set2` | Difference (elements in set1 not in set2) |
| `set++` | Returns a new set with each element incremented by 1 |
| `set1 > set2` | True if set1 has more elements |
| `set1 < set2` | True if set1 has fewer elements |

---

### `cpp_genetic_algo/`

**Language:** C++  
**Topic:** Genetic algorithm approximating the minimum rectilinear Steiner tree

**Algorithm overview:**

The program reads a set of 2D points from `task.txt` and attempts to find the minimum-length rectilinear tree connecting all of them. It uses a chromosome-based genetic approach with three chromosome types per individual:

| Chromosome | Role |
|------------|------|
| `ConnectionChromosome` | Defines which points are connected (edge list) |
| `OrderChromosome` | Defines the order in which edges are drawn |
| `VariantChromosome` | For each edge: go horizontal-first (0) or vertical-first (1) |

**Population structure per generation:**

- 10 parents — generated or carried over from previous generation
- 10 children — created via single-point crossover of parent `ConnectionChromosome`s
- 10 mutants — copies of children with one bit flipped in `VariantChromosome`

**Termination:** The algorithm stops when the minimum tree length stays unchanged for 3 consecutive generations.

**Input format (`task.txt`):**
```
x1 y1
x2 y2
...
```
One point per line. Enter the number of points when prompted at runtime.

**Output:** All intermediate arrays and trees are written to `result.txt`. Final minimum length and total generation count are printed to stdout.

**Build:**
```bash
g++ -std=c++17 -O2 -o genetic main.cpp
./genetic
```

---

## Requirements

| Project | Runtime |
|---------|---------|
| `advanced-csharp`, `lab1`–`lab4` | .NET 8+ |
| `cpp_genetic_algo` | C++17, any standard compiler |

---

## Notes

- All C# projects target .NET 8. Create a `.csproj` per folder or add them to a solution as needed.
- The C++ project has no external dependencies beyond the standard library.
- Russian-language console strings are preserved in C# projects where they were part of the original assignment.
