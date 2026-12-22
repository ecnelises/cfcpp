#include <functional>
int two() {
  std::function<int()> f = []() { return 22; };
  return f();
}
