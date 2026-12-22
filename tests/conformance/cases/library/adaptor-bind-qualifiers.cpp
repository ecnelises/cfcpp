/* cf-test
purpose = "All four cv-ref call forms forward the stored callable and arguments in the corresponding category"
clauses = ["func.bind.partial","func.require"]
mode = "run"
result = 42
hosted = true
[cxx20]
clauses = ["func.bind.front","func.require"]
*/
#include <functional>
struct F {
  int operator()(int &v) & { return ++v; }
  int operator()(const int &v) const & { return v + 1; }
  int operator()(int &&v) && { return v + 2; }
  int operator()(const int &&v) const && { return v + 3; }
};
int main() {
  auto x = std::bind_front(F{}, 40);
  const auto y = x;
  return x() == 41 && y() == 41 && std::move(y)() == 43 && std::move(x)() == 43
             ? 42
             : 0;
}
