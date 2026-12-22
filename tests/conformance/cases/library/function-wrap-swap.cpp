/* cf-test
purpose = "The nonmember swap exchanges two different kinds of callable targets"
clauses = ["func.wrap.func.alg","func.wrap.func.mod"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
int f(int x) { return x + 1; }
int main() {
  std::function<int(int)> a = f, b = [](int n) { return n * 2; };
  std::swap(a, b);
  return a(b(20));
}
