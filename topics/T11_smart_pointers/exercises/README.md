# T11 Exercises

## 1. Trace

`auto parent = std::make_shared<Node>(); auto child = std::make_shared<Node>(); parent->next = child; child->back = parent;` where `next` is `shared_ptr<Node>` and `back` is `weak_ptr<Node>`. What is `parent.use_count()`, and what is `child.use_count()`?

## 2. Fix the code

`Port` is allocated with `new` and must be released by `close_port`, which clears a non-negative `fd` and then `delete`s the object. Express that as a `unique_ptr` with a function-pointer deleter. After `reset`, the pointer is empty. Do not use a second `shared_ptr` to the same raw pointer.

```cpp
Port* port = new Port{4};
close_port(port);
```

A compiling solution is `../solutions/custom_deleter.cpp`. The sample `fd` was `4` before release.

## 3. System question

A connection object is `shared_ptr` from the acceptor thread, the read thread, and a timer thread, and it also stores a `shared_ptr` to a `Listener` that stores a `shared_ptr` back to the connection. Describe the ownership you would accept, and which edge becomes a `weak_ptr`.
