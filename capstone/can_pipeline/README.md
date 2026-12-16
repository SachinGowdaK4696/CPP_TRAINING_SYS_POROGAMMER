# T42 Capstone: bounded CAN pipeline

A host program that decodes an invented wheel-speed frame, queues it in a fixed buffer, and counts drops. There is no CAN controller. The frame layout matches T36: id `0x123`, little-endian raw speed in bytes 0 and 1, counter in byte 6, CRC-8 of the first seven bytes in byte 7, scale left as a raw integer so the test does not depend on `double`.

## What the steady-state path is allowed to do

`BoundedQueue` stores `CanFrame` values in a `std::array` inside the queue object. `try_push` either copies a frame into a free slot or increments a drop counter. It does not allocate. The worker thread is started in `start()`, which may allocate the thread's stack. That is startup. `stop()` closes the queue, wakes the worker, and joins. The destructor calls `stop()`, so a return or an exception still joins. That is the RAII lifetime from T07 and T25.

The worker is the only consumer. `submit` may be called from one thread. This is not the lock-free SPSC ring from T28. It is the mutex queue a review should accept until a measurement says otherwise.

## Run

```bash
cmake -S . -B build -DCPPTRAINING_SANITIZERS=ON
cmake --build build -j
ctest --test-dir build --output-on-failure
./build/capstone_can_pipeline
```

The binary prints a median decode time, in nanoseconds, from 1000 synchronous calls, the throughput of that batch, and the throughput of a threaded run of 200 frames (startup, queueing, and drain included). It also prints how many of those 200 frames were decoded or dropped. Every submit is either accepted or counted as a drop. After `stop()`, decoded plus rejected plus dropped equals 200. Rejected stays 0 because every submitted frame is well formed. A short DLC and a bad CRC are covered by `capstone_decoder_test`. A full queue is covered by `capstone_queue_test`.

`sync_median_ns` and the two frame rates are `steady_clock` samples on this host, not a WCET and not a HIL result (T30, T34, T41).

## Review sheet

Use this list on the code, not as a status report.

- **Ownership.** `Pipeline` owns the queue and the thread. `stop` joins before the members are destroyed. The caller does not keep a pointer into a queue slot.
- **Bound.** Capacity is 8. The 9th queued frame is a drop, not a heap growth. The test uses capacity 2 so the drop is forced.
- **Failure.** Bad id, short DLC, and bad CRC return `Decoded::ok == false` and the worker counts a reject. They do not throw.
- **Concurrency.** The mutex guards head, tail, size, and the slots. The worker's counters are read after `join`, which is the happens-before edge. Do not read `decoded()` from another thread while the worker runs.
- **Tests.** Good frame, short DLC, bad CRC, overflow. A change that deletes the DLC check fails `RejectsAShortDlc`.
- **Measurement.** The median and `sync_frames_per_s` are from the synchronous decoder. `pipeline_frames_per_s` includes thread startup. The threaded run also reports drops. None of those numbers is a reason to remove the CRC.

## What this does not claim

It does not speak SocketCAN, it does not implement ISO-TP or UDS, and it does not inherit priority. Those are T36, T35, and T34. The point of the capstone is the bound, the join, the reject path, and a number you can regenerate.
