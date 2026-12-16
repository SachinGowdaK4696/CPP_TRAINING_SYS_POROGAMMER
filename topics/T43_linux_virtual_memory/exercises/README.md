# T43 Exercises

## 1. Trace

`/proc/self/status` contains `VmSize: 4000 kB` and `VmRSS: 500 kB`. The process has just `mmap`'d 1 GB with `PROT_NONE` and has not stored through that pointer. Which counter moves, and which one is the amount of RAM the process is using right now?

## 2. Fix the code

`kb_field` is given a `status` blob and a key. It must return the kilobyte value of that key. The draft returns the first integer in the blob, so a request for `VmRSS` returns `VmPeak`.

```cpp
long kb_field(const std::string& text, const std::string& key) {
  (void)key;
  return std::strtol(text.c_str(), nullptr, 10);
}
```

A compiling solution is `../solutions/parse_rss.cpp`. On the sample text there, `VmRSS` is 900 and `VmSize` is 1800.

## 3. System question

A cache inserts `shared_ptr` nodes and erases the map entries on a timer, but RSS never returns to the baseline. The author says `free` is broken because the smaps `Anonymous` line stays high. What do you check before you agree, and what ownership bug produces this without a broken `free`?
