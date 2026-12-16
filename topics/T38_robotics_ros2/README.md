# T38 Robotics C++ and ROS 2

This topic is an outline. It is optional. ROS 2 is a middleware and a set of conventions for robots, and it is not required to be a strong C++ system programmer. There is no example target, no package, and no solved exercise. Nothing here starts a node.

## Why it is optional

A ROS 2 system adds a build (`colcon`), a graph of nodes, and a DDS implementation under `rclcpp`. That is a product stack. The bugs people hit inside it are the bugs from the rest of this course: a callback that blocks, a queue that grows, a timestamp from the wrong clock, and a shared pointer cycle between nodes. Learn ROS 2 when you are actually on a robot or a simulator. The C++ underneath is already on the syllabus.

## Concept map

**Nodes** are the processes or the objects that publish, subscribe, and offer services. A node is not a place to hide an unbounded `std::vector` of every scan.

**Executors** run callbacks. The single-threaded executor runs one callback at a time on its thread. A multi-threaded executor runs several. A callback that takes a mutex another callback needs, or that does a long decode, stalls the executor. That is the reactor lesson (T32, T35): the wait loop stays short, and heavy work is queued with a bound.

**Callback groups** decide which callbacks may run in parallel. The default grouping surprises people who thought two subscriptions were serialized. Read the group before you share a member without a mutex.

**DDS QoS** is the contract on a topic: reliability, durability, history depth, deadline. A reliable policy with an infinite history is an unbounded buffer. A best-effort sensor stream with a depth of one drops old scans, which is often what a control loop wants. "Reliable" is not automatically the safe choice if the consumer cannot keep up.

**Sensor pipelines** are a chain from a driver to a filter to a controller. Each stage has a rate and a timestamp. Dropping or delaying a scan has to be visible. A `string` allocation per point is the T30 bug in a new costume.

**Timestamps.** A message time, a receive time, and a control-loop time are different clocks. Mixing them without a conversion produces a velocity from a negative dt. Use one clock for the control law and convert at the boundary. `std::chrono::steady_clock` does not match a sensor's hardware clock by itself.

**Eigen** is the usual C++ library for small matrices and vectors in robotics. It is header-heavy and it cares about alignment. Pass maps and blocks by reference types Eigen documents. Do not invent a second matrix type for one dot product unless you have a reason.

**Transforms** (`tf`) are a tree of frames over time. A lookup asks "where was frame A in frame B at time t". The lookup fails when the tree does not have that time yet. Handle the failure. Do not block the control callback until a transform arrives.

**Real-time control** on top of ROS 2 is a split. The deterministic loop often should not be an ordinary subscription callback. It should be a thread with a bounded exchange (a double buffer or a fixed queue) from the ROS side, the same split as the capstone. QoS and executor settings do not turn a Linux desktop into a hard real-time controller (T34).

## How it connects

- T35 is the process, the executor thread, and the shutdown join.
- T36's "check the counter and do not trust a replay" is the same instinct as a sensor header you did not timestamp.
- The capstone is the bounded queue between a producer and a decoder. A ROS subscription is another producer. The review question does not change: what happens when the consumer is late.

## If you study it later

Install a current ROS 2 distribution and run one talker and one listener. Then add a deadline QoS and a callback that sleeps, and watch the executor stall. Only after that, put a controller on its own thread and cross a bounded buffer. Leave Eigen and `tf` until a real frame tree needs them.
