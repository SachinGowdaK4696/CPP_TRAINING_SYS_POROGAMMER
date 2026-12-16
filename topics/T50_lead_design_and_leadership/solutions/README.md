# T50 Solutions

## 1. Trace

Two records are stored. The third is a drop. Shutdown must still start or release the worker, drain or explicitly discard those two by the policy you wrote down, wake anyone waiting, and join the worker. Destroying a joinable `std::thread` without that join terminates the process.

## 2. Fix the code

See [bounded_submit.cpp](bounded_submit.cpp). The queue is an array of two slots. `submit` increments `dropped` and returns false when `size` is already 2. Three submits therefore accept 2 and drop 1.

## 3. System question

On the next hang, capture two rounds of all-thread backtraces, the queue depths, and the build id before anyone restarts. A restart today is an acceptable mitigation if the incident lead agrees and the evidence is already saved. The permanent fix is the deadlock, the stuck predicate, or the pool starvation the stacks show, plus a test and an alert on queue age. An hourly cron is an admission that the cause is still unknown.
