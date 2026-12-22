/* cf-test
purpose = "Assignment from a reference wrapper retains a reference to external callable state"
clauses = ["func.wrap.func.con"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
struct F {
  int n;
  int operator()(int x) { return n += x; }
};
int main() {
  F x{40};
  std::function<int(int)> f;
  f = std::ref(x);
  f(2);
  return x.n;
}
