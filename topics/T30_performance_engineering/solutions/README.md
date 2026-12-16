# T30 Solutions

## 1. Trace

`Sample` carries `flags` beside `value`, so a scan of `value` loads flags it does not use. A packed `vector<int>` of values puts more useful words on each cache line. That is a reason SoA can win for this loop. One `steady_clock` sample also includes noise, cold caches, and the current optimization level. `examples/aos_soa.cpp` prints both durations and only fails the process if the sums differ.

## 2. Fix the code

See [reserve_hot_path.cpp](reserve_hot_path.cpp). The vector is reserved to the input count before the loop. Evens are `push_back`ed. Odds are skipped. The sum of 2 and 4 is 6. The allocation, if the implementation allocates on `reserve`, happens before the per-element work. The hot loop does not construct a fresh vector.

## 3. System question

Removing the copy is a lifetime bug if the socket or DMA buffer is reused for the next frame before the decoder finishes, or if another thread reads the buffer without a happens-before edge from the receive completion. Zero-copy needs that contract written down and tested.

The bound stays: a fixed number of frame slots, a drop counter when every slot is busy, and no heap growth on the steady-state path. Eliminating `memcpy` is not permission to queue unbounded work. The capstone pipeline keeps that bound even though it copies a frame into a preallocated slot, which is the conservative choice when the lifetime of a kernel buffer is not under our control.
