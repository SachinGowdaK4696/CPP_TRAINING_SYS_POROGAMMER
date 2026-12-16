# T50 Exercises

## 1. Trace

A logger queue holds 2 records. The worker is not running. Producers submit 3 records and each submit either stores a record or increments a drop counter. How many records are stored, how many are dropped, and what must shutdown still do if the worker is started afterwards?

## 2. Fix the code

`BoundedLog::submit` must refuse the third record. Capacity is 2. A drop increments a counter and returns false. The stored count stays 2.

```cpp
bool submit(Record record) {
  slots_.push_back(record);
  return true;
}
```

A compiling solution is `../solutions/bounded_submit.cpp`.

## 3. System question

A client asks for a cron restart every hour because a worker pool stops making progress about that often. You have not captured stacks yet. What do you preserve on the next hang, what mitigation do you accept for today, and what do you refuse to call the permanent fix?
