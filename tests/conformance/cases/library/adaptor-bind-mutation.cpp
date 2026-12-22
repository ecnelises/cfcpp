/* cf-test
purpose = "Storage for a bound value is private to each copy of the forwarding wrapper"
clauses = ["func.bind.partial","func.require"]
mode = "run"
result = 42
hosted = true
[cxx20]
clauses = ["func.bind.front","func.require"]
*/
#include <functional>
struct Increment {
  int operator()(int &v) const { return ++v; }
};
int main() {
  auto x = std::bind_front(Increment{}, 40);
  auto y = x;
  x();
  return y() == 41 ? x() : 0;
}
