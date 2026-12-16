# T06 Exercises

## 1. Trace

`Base` has a virtual `name()` returning `"base"`. `Derived` overrides it and returns `"derived"`. What does each call print?

```cpp
Derived concrete;
Base copy = concrete;
Base& alias = concrete;
copy.name();
alias.name();
```

## 2. Fix the code

`Channel` is a polymorphic base. `UartChannel` must override `name()` so a `Channel*` to a `UartChannel("ttyS0")` returns `uart:ttyS0`. Deleting the object through `unique_ptr<Channel>` must be defined behavior. Mark the override and the class appropriately.

```cpp
class Channel {
 public:
  explicit Channel(std::string name) : name_(std::move(name)) {}
  ~Channel() = default;
  virtual std::string name() const { return name_; }
 private:
  std::string name_;
};

class UartChannel : public Channel {
 public:
  explicit UartChannel(std::string name) : Channel(std::move(name)) {}
  std::string name() const { return Channel::name(); }
};
```

The non-virtual destructor is the defect to remove. Do not `delete` through `Channel*` until it is virtual. A compiling solution is `../solutions/override_dtor.cpp`.

## 3. System question

A board-support package inherits `Gpio`, `Spi`, and `Logger` into one `Board` class so `main` can pass a `Board&` everywhere. What coupling did that create, and what shape would you accept in review?
