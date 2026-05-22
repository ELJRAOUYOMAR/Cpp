# C++ Exception Handling — Complete Reference

> A deep-dive into `try`, `catch`, `throw`, RTTI, RAII, and how they all live inside your process.

---

## Table of Contents

1. [How try-catch works](#1-how-try-catch-works)
2. [Stack unwinding](#2-stack-unwinding)
3. [Where the exception object lives in memory](#3-where-the-exception-object-lives-in-memory)
4. [RTTI — Runtime Type Information](#4-rtti--runtime-type-information)
5. [RAII — Resource Acquisition Is Initialization](#5-raii--resource-acquisition-is-initialization)
6. [The "runtime" — what it actually is](#6-the-runtime--what-it-actually-is)
7. [Where .rodata lives and who owns it](#7-where-rodata-lives-and-who-owns-it)
8. [Common pitfalls](#8-common-pitfalls)

---

## 1. How try-catch works

```cpp
try {
    foo();               // normal execution
} catch (const MyError& e) {
    // recovery
} catch (const std::exception& e) {
    // fallback
} catch (...) {
    // catch-all
}
```

When `throw` executes:

1. The exception object is **copy-constructed into safe storage** (not the stack)
2. The runtime begins **stack unwinding** — walking back up the call chain
3. Each frame's destructors are called (**RAII guarantee**)
4. The first matching `catch` clause is found via **RTTI type matching**
5. Control resumes inside that `catch` block

### The three zones

```
┌─────────────────────────────────────────────┐
│  try block  —  normal execution zone        │
│                                             │
│  main() ──► foo() ──► bar()  ← throw site  │
│  [EH tables compiled into binary, zero cost]│
└─────────────────────────────────────────────┘
                    │ throw
                    ▼
┌─────────────────────────────────────────────┐
│  stack unwinding  —  propagation zone       │
│                                             │
│  exception object → copied to TLS buffer   │
│  destructors fire in reverse order          │
│  RTTI type matching per frame               │
│  no match → std::terminate()               │
└─────────────────────────────────────────────┘
                    │ match found
                    ▼
┌─────────────────────────────────────────────┐
│  catch handler  —  recovery zone            │
│                                             │
│  catch (const MyError& e) { ... }           │
│  catch by const ref — avoids slicing        │
└─────────────────────────────────────────────┘
```

---

## 2. Stack unwinding

When an exception propagates, the runtime **pops each stack frame**, calling destructors of all live local objects in reverse construction order.

```cpp
void bar() {
    File f("data.txt");   // constructed
    throw MyError();      // unwind starts here
    // ~File() called automatically — even though we threw
}
```

### Unwinding order example

```
call stack before throw:        unwinding order:
─────────────────────           ──────────────────
main()   ← try/catch            (4) catch runs here
  foo()  ← Widget w, Bar b      (3) ~Bar(), ~Widget() called
    bar() ← File f, throw       (1) ~File() called first
      baz() ← throw site        (2) baz frame popped
```

### EH tables — zero-cost model

The compiler embeds **exception handling tables** (`.gcc_except_table` section) into your binary at compile time. These describe:

- Which objects are alive at every instruction
- How to destroy them (destructor addresses)
- Where the nearest matching `catch` is

**No overhead when no exception is thrown.** Cost is only paid when an exception actually propagates.

```bash
# Inspect EH tables in your binary
readelf -S ./binary | grep gcc_except
objdump -s -j .gcc_except_table ./binary
```

---

## 3. Where the exception object lives in memory

The thrown object **cannot stay on the stack** — the frame that created it is about to be destroyed. The C++ ABI defines a specific storage strategy.

### Primary path — Thread-Local Storage buffer

`libstdc++` reserves a **~1 KB per-thread buffer** in TLS specifically for exception objects. No `malloc`, no heap.

```
Thread-Local Storage (TLS)
┌──────────────────────────────────────┐
│  __cxa_eh_globals                    │
│  ├── caughtExceptions (linked list)  │
│  ├── uncaughtExceptions (count)      │
│  └── exception buffer (~1 KB)        │
│       ├── __cxa_exception header     │  ← bookkeeping
│       │    ├── type_info*  (RTTI)    │
│       │    ├── destructor ptr        │
│       │    └── next* (for nesting)   │
│       └── [your MyError object]      │  ← actual object
└──────────────────────────────────────┘
```

### Fallback path — heap

If the object is too large for the TLS buffer, `__cxa_allocate_exception` calls `malloc`.

```
malloc fails during exception allocation
           │
           ▼
    std::terminate()     ← unrecoverable
```

### Exception object lifetime

| Event | What happens |
|-------|-------------|
| `throw MyError()` | Copy-constructed into TLS buffer |
| During unwinding | Object stays alive, RTTI tag travels with it |
| Inside `catch` block | Still alive, accessible via `e` |
| `catch` block exits normally | `__cxa_end_catch` calls destructor, frees buffer |
| `throw;` (rethrow) | **No copy** — reuses same object in buffer |
| Nested `throw` inside `catch` | New object pushed, linked list in `__cxa_eh_globals` |

> **Rule:** Never `delete` the exception object manually. Never catch by value if the type has a non-trivial destructor.

### Call sequence on `throw`

```
your .text
  └─► __cxa_allocate_exception()   [libstdc++.so]
        └─► writes into TLS buffer
  └─► __cxa_throw()                [libstdc++.so]
        └─► _Unwind_RaiseException() [libgcc_s.so]
              └─► reads .gcc_except_table [your binary]
                    └─► calls destructors
                          └─► finds catch → lands
```

---

## 4. RTTI — Runtime Type Information

RTTI is **metadata the compiler bakes into your binary** describing the type of every class with virtual functions. It enables type inspection at runtime.

### What it enables

```cpp
Animal* a = new Dog();

// dynamic_cast — safe downcast, nullptr on failure
Dog* d = dynamic_cast<Dog*>(a);   // ok
Cat* c = dynamic_cast<Cat*>(a);   // nullptr

// typeid — inspect or compare types at runtime
std::cout << typeid(*a).name();           // "Dog" (mangled)
bool same = typeid(*a) == typeid(Dog{});  // true
```

### Where it lives

```
ELF binary (.rodata section — read-only)
┌─────────────────────────────────────────┐
│  type_info object for Dog               │
│  ├── pointer to type name string        │
│  └── pointer to parent type_info (Base) │
│                                         │
│  vtable for Dog                         │
│  ├── slot -1: pointer to type_info      │  ← RTTI hook
│  ├── slot 1: Dog::virtualMethod()       │
│  └── ...                                │
└─────────────────────────────────────────┘
```

Every object with virtual functions carries a hidden **vptr** pointing into its vtable. Slot 0 of the vtable points to the `type_info`. This is how the runtime "follows the chain" to get the real type.

### Relation between RTTI and Vtable
#### What they are independently
**vtable** — a **compiler-generated** array of function pointers. One per class that has virtual functions. Its purpose is dynamic dispatch — calling the right overridden method at runtime.

**RTTI** (`type_info`) — a **compiler-generated** metadata object. Its purpose is type identification — knowing what type an object actually is at runtime.

#### How they connect
The vtable has a slot at index -1 (just before the function pointers) that holds a pointer to the type_info object. This is how the runtime "follows the chain" from an object to its type.
```
your object in memory
┌──────────────┐
│   vptr       │──────────────────────────────────┐
│   field1     │                                  │
│   field2     │                                  ▼
└──────────────┘                       vtable (in .rodata)
                                       ┌─────────────────────┐
                                       │ slot -1: type_info* │──► type_info object
                                       │ slot  0: ~Dog()      │    ├── name: "Dog"
                                       │ slot  1: speak()     │    └── base: Animal*
                                       │ slot  2: move()      │
                                       └─────────────────────┘
```

So the relationship is:

- vtable contains a pointer to type_info
- type_info does not contain the vtable
- Both live in .rodata
- Both are generated by the compiler

### Role in exception matching

```cpp
throw MyError("oops");
// __cxa_exception header stores:  type_info* → MyError's type_info

// unwinder checks each catch clause:
catch (SpecificError& e)   // typeid(thrown) == typeid(SpecificError)?  no
catch (std::exception& e)  // is MyError derived from std::exception?   yes → match
```

The unwinder walks the **inheritance graph** stored in `.rodata` to check base class matches. First match wins.

### Disabling RTTI

```bash
g++ -fno-rtti your_code.cpp
```

> **Warning:** disabling RTTI breaks `dynamic_cast`, `typeid`, and C++ exceptions. Only do this on embedded targets where binary size is critical and you have no exceptions.

---

## 5. RAII — Resource Acquisition Is Initialization

RAII is a **coding pattern**, not a language feature. The idea: bind a resource's lifetime to an object's lifetime. The constructor acquires, the destructor releases — **guaranteed**, even on exception.

### The problem RAII solves

```cpp
// WITHOUT RAII — resource leak on exception
void bad() {
    FILE* f = fopen("data.txt", "r");
    process(f);    // throws? fclose never called — FILE* leaked
    fclose(f);
}

// WITH RAII — destructor guaranteed to run
struct FileGuard {
    FILE* f;
    FileGuard(const char* path) : f(fopen(path, "r")) {}
    ~FileGuard() { if (f) fclose(f); }

    // non-copyable — resource has one owner
    FileGuard(const FileGuard&) = delete;
    FileGuard& operator=(const FileGuard&) = delete;
};

void good() {
    FileGuard g("data.txt");
    process(g.f);  // throws? ~FileGuard() runs during unwinding — file closed
}
```

### Scope = lifetime

```
{ ← scope opens
    std::unique_ptr<T> p = ...;   // constructor: allocates
    std::lock_guard<M> lk(m);     // constructor: locks mutex
    std::fstream f("file.txt");   // constructor: opens file

    do_work();   // may throw

} ← scope closes (or unwinds)
    // ~fstream()    → file closed
    // ~lock_guard() → mutex unlocked
    // ~unique_ptr() → memory freed
    // ORDER: reverse of construction — always
```

### Standard library RAII wrappers

| Wrapper | Resource | Destructor action |
|---------|----------|------------------|
| `std::unique_ptr<T>` | heap memory | `delete` |
| `std::shared_ptr<T>` | heap memory (ref-counted) | `delete` when count hits 0 |
| `std::lock_guard<M>` | mutex | `unlock()` |
| `std::unique_lock<M>` | mutex (flexible) | `unlock()` |
| `std::fstream` | file handle | `close()` |
| `std::vector<T>` | heap buffer | frees internal array |
| `std::jthread` | OS thread | `join()` |

### Writing your own RAII wrapper

```cpp
template<typename T, typename Deleter>
class ScopedResource {
    T resource_;
    Deleter deleter_;
public:
    explicit ScopedResource(T r, Deleter d)
        : resource_(r), deleter_(d) {}

    ~ScopedResource() { deleter_(resource_); }

    T get() const { return resource_; }

    ScopedResource(const ScopedResource&) = delete;
    ScopedResource& operator=(const ScopedResource&) = delete;
};

// usage
auto conn = ScopedResource(db_connect(), db_disconnect);
```

---

## 6. The "runtime" — what it actually is

There is **no separate runtime process**. "The C++ runtime" means two shared libraries mapped into your process at load time.

```
your process address space
┌────────────────────────────────────────────────┐
│                                                │
│  your binary (.text, .rodata, .data)           │
│  ├── your compiled code                        │
│  ├── .gcc_except_table  (EH tables)            │
│  └── .rodata  (type_info, vtables)             │
│                                                │
│  libstdc++.so  (mmap'd shared lib)             │
│  ├── __cxa_allocate_exception()                │
│  ├── __cxa_throw()                             │
│  ├── __cxa_begin_catch()                       │
│  └── __cxa_end_catch()                         │
│                                                │
│  libgcc_s.so  (mmap'd shared lib)              │
│  └── _Unwind_RaiseException()  ← stack walker  │
│                                                │
│  TLS segment (per thread)                      │
│  └── __cxa_eh_globals + exception buffer       │
│                                                │
│  stack (per thread, grows down)                │
│  heap (malloc arena)                           │
│                                                │
└────────────────────────────────────────────────┘
```

Everything executes as **ordinary machine instructions in your thread**. No OS calls during exception propagation (beyond what was set up at load). No context switches. No separate process.

```bash
# Confirm which libs are mapped into your process
cat /proc/<pid>/maps | grep -E "libstdc|libgcc"

# Or at link time
ldd ./your_binary
```

---

## 7. Where .rodata lives and who owns it

### The journey from source to RAM

```
C++ source
    │
    ▼  g++ / clang++  (compiler)
    │  emits type_info, vtables, EH tables
    │  writes into .rodata of each .o file
    │
    ▼  ld  (linker)
    │  merges all .rodata sections from every .o and lib
    │  assigns final virtual addresses
    │
    ▼  ELF binary on disk
    │  .rodata baked in as a read-only segment
    │
    ▼  execve()  →  OS kernel
    │  calls mmap() on ELF segments
    │  maps .rodata with PROT_READ  (no write, no execute)
    │
    ▼  process address space
       .rodata region — hardware-enforced read-only
       shared across all processes loading the same binary
```

### Responsibility table

| Stage | Tool / Component | Responsibility |
|-------|-----------------|---------------|
| Emission | `g++` / `clang++` | Generates `type_info`, vtables, EH tables; writes into `.rodata` of `.o` files |
| Merging | `ld` (linker) | Collects all `.rodata` from every `.o` and lib; merges into one segment; assigns addresses |
| Loading | Linux kernel (`execve`) | `mmap()`s ELF segments into process; sets `PROT_READ` page permissions |
| Accessing | Your code + `libstdc++` | Reads `type_info` via vptr during `dynamic_cast`, `typeid`, exception matching |

### Key properties

```
Permission:  PROT_READ only
             └── MMU enforces this at hardware level
             └── write attempt → page fault → SIGSEGV

Sharing:     same physical RAM pages mapped into every
             process that loads the same binary/lib
             └── saves RAM system-wide
             └── copy-on-write if write attempted (impossible here)

Lifetime:    exists for the entire process lifetime
             never malloc'd, never free'd
```

### Inspect it yourself

```bash
# View all sections and their sizes
readelf -S ./binary

# Dump .rodata contents (type_info names visible as strings)
objdump -s -j .rodata ./binary

# See .rodata mapped in a live process
cat /proc/<pid>/maps | grep r--p

# Demangle type_info names
objdump -s -j .rodata ./binary | strings | c++filt
```

---

## 8. Common pitfalls

### Catch by value — object slicing

```cpp
// BAD — copies and slices derived type info
catch (MyError e) { }

// GOOD — no copy, no slice, polymorphism preserved
catch (const MyError& e) { }
```

### Throwing inside a destructor

```cpp
// DANGEROUS — if already unwinding, std::terminate() is called
~MyClass() {
    throw SomeError();  // never do this
}

// SAFE — swallow or log instead
~MyClass() noexcept {
    try { cleanup(); }
    catch (...) { /* log */ }
}
```

### Exception in noexcept function

```cpp
void foo() noexcept {
    throw MyError();  // std::terminate() — no unwinding
}
```

### Two active exceptions

```cpp
catch (const Error& e) {
    throw AnotherError();  // ok — replaces current exception
    // throw;              // ok — rethrows same object (no copy)
}
```

### Summary table

| Situation | Result |
|-----------|--------|
| No `catch` matches | `std::terminate()` → abort |
| `throw` in destructor during unwind | `std::terminate()` |
| `throw` in `noexcept` function | `std::terminate()` |
| Catch by value | Object sliced, copy constructed |
| `throw;` (bare rethrow) | Same object, no copy |
| Nested exception (`throw` in `catch`) | Linked list in `__cxa_eh_globals` |

---

## Quick mental model

```
throw   →  cut object from stack, store in TLS buffer
           │
           ▼
unwind  →  pop frames, fire destructors (RAII safety net)
           │
           ▼ RTTI type matching at each frame
           │
catch   →  first match wins, object handed to handler
           │
           ▼ catch block exits
           └─► __cxa_end_catch: destructor called, buffer freed
```

**RTTI** = navigation (finds the right `catch`)  
**RAII** = safety net (nothing leaks on the way there)  
**`.rodata`** = the map (compiled in, read-only, zero runtime cost)

---

*Generated from a deep-dive conversation on C++ internals.*