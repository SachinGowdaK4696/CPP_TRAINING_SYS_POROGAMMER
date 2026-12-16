# T49 Solutions

## 1. Trace

The page cache still held the file's pages, so the VFS read was served from RAM. That is why the device counter stayed still and no major fault was required. A minor fault is possible if the page had to be mapped into this process and was already resident. The parser did not get faster.

## 2. Fix the code

See [map_permissions.cpp](map_permissions.cpp). The second whitespace-separated field is the permission string. `r-xp` has `r` and `x`. `r--p` does not, even when the path contains the character `x`.

## 3. System question

The shell prepends a directory to the loader search through `LD_LIBRARY_PATH`. Systemd does not read that profile, so the loader uses RPATH/RUNPATH, the cache, and the default paths, and misses a library that lives only in the engineer's directory. Put the library in a default path in the package, or link the binary with a `RUNPATH` you intend to support. Check the result with `readelf -d`. Leave `LD_LIBRARY_PATH` out of the unit.
