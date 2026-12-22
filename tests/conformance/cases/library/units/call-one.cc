#include <functional>
int one() {
  std::function<int()> f = []() { return 20; };
  return f();
}
