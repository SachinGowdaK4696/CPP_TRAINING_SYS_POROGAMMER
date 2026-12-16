# T05 Exercises

## 1. Trace

Members are declared `a_` then `b_`. The constructor is written `: b_("b"), a_("a")`. Construction of each member prints its label. What is the print order of the constructors, and what is the print order of the destructors after the object goes out of scope?

## 2. Fix the code

`Sensor` should own a name and a const id. The constructor must not assign `id_`. `name_` should be move-initialized from the argument. Build a `const Sensor` and print its name and id. A `const` object must be able to call the getters, so those getters are `const`.

```cpp
class Sensor {
 public:
  Sensor(std::string name, int id) { name_ = std::move(name); id_ = id; }
  std::string& name() { return name_; }
  int id() { return id_; }
 private:
  std::string name_;
  const int id_;
};
```

A compiling solution is `../solutions/const_member.cpp`.

## 3. System question

A `Port` constructor takes `int baud` and is not `explicit`. A function `void open_default(Port port);` is called as `open_default(115200);`. Separately, `Port`'s constructor configures hardware. Why is the implicit conversion a problem on a device API, and what two changes do you want?
