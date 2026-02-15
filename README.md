## C++ Explorations

Playing around with modern C++ : smart pointers, threads, templates, RAII, and whatever else I get curious about. This is my personal playground for experiments and learning.

## Current Contents

### smart_pointers

Examples exploring C++ smart pointers:

- `unique.cpp` — `unique_ptr` experiments  
- `shared.cpp` — `shared_ptr` basics  
- `weak.cpp` — `weak_ptr` usage  
- `shared_and_weak.cpp` — mixing `shared_ptr` & `weak_ptr`  
- `without.cpp` — raw pointers / manual memory  
- `a.out` — compiled binaries (can ignore)

### TODO

- Concurrency primitives (threads, mutex, atomics)  
- Templates & generic programming  
- RAII & memory management tricks  
- Misc C++17/20/23 experiments  

## How to Run

```bash
# Go to folder
cd smart_pointers

# Run g++ with c++23 (just to be safe)
g++ -std=c++23 unique.cpp -o unique && ./unique
```