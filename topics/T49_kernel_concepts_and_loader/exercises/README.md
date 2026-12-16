# T49 Exercises

## 1. Trace

A process calls `read` on a file it read a moment ago. The second call does not increase the disk's read counter. Major page faults do not move. What satisfied the second `read`, and which kernel object is that?

## 2. Fix the code

`executable_mapping` must decide from the permission column, the second field. The draft searches the whole line for `x`, so a read-only mapping of `/opt/export/libx.so` looks executable.

```cpp
bool executable_mapping(const std::string& line) {
  return line.find('x') != std::string::npos;
}
```

A compiling solution is `../solutions/map_permissions.cpp`. The `r-xp` line is executable. The `r--p` line whose path contains `x` is not.

## 3. System question

A service runs correctly when launched from an engineer’s shell and fails to find `libvendor.so` under systemd. The shell profile exports `LD_LIBRARY_PATH`. What is the loader doing in each case, and what do you change in the package instead of copying the profile into the unit?
