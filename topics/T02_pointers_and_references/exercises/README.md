# T02 Exercises

The snippets in exercise 1 and 2 include dangling uses. Do not compile those snippets. Reason about them, then write only the corrected program for exercise 2.

## 1. Trace

```cpp
void bump(int* p) { *p += 1; }
void bump_ref(int& r) { r += 1; }

int a = 1;
int* p = &a;
int* const fixed = p;
const int* view = p;
bump(p);
bump_ref(a);
```

After this, what is `a`? Which of `p`, `fixed`, and `view` can be reseated, and which can be used to write `a`?

## 2. Fix the code

The author wanted a function that appends a unit onto the caller's string, and a function that returns the larger of two caller-owned `int`s without copying them into a dangling temporary. They also left a null check written as `NULL`.

```cpp
std::string& make_label() {
  std::string text = "rail";
  text += " mV";
  return text;
}

const int& larger(int a, int b) {
  return (a < b) ? b : a;
}

void run() {
  const std::string& label = make_label();
  int x = 3;
  int y = 4;
  const int& m = larger(x, y);
  int* p = NULL;
  if (p == NULL) {
    return;
  }
}
```

`make_label` returns a reference to its local. `larger` returns a reference to a parameter that is a copy and dies on return. Rewrite so the caller owns the string, `larger` binds references to the caller's objects, and the empty pointer is `nullptr`. A compiling solution is `../solutions/borrow_without_dangling.cpp`.

## 3. System question

A timer callback is registered as `void (*)(void*)` with the address of a stack-allocated `Job`. The register function returns, the thread waits on a condition variable, and the callback fires. Later someone "optimizes" by registering and then returning from the function that owns `Job`, expecting the wait to happen in the caller of *that* function. Where is the borrow still valid, and what would you require in the API comment?
