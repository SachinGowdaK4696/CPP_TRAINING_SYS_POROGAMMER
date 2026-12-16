# T06 Solutions

## 1. Trace

`Base copy = concrete` slices. `copy.name()` uses `Base::name()` and returns `"base"`. `Base& alias` does not slice. `alias.name()` is a virtual call and returns `"derived"`.

## 2. Fix the code

See [override_dtor.cpp](override_dtor.cpp). `Channel::~Channel` is virtual. `UartChannel` is `final` and `name()` is marked `override`. The override prepends `uart:` to the base name. `unique_ptr<Channel>` destroying a `UartChannel` is defined because the destructor is virtual.

## 3. System question

`Board` is forced to be a GPIO, an SPI controller, and a logger at once. Every function that takes `Board&` can see all three APIs, so a logger change can force a rebuild of SPI clients, and a test cannot substitute just one of them. Construction order and a future second SPI port become inheritance problems.

I would accept `Board` as a concrete owner that *contains* a GPIO, an SPI, and a logger, and passes `Gpio&` or an interface to the functions that need them. Interfaces stay abstract and separate. `Board` is not a subtype of every chip it holds.
