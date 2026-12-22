/* cf-test
purpose = "Throwing target construction leaves the old function callable"
clauses = ["func.wrap.func.con"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
struct Bad {
  Bad() = default;
  Bad(const Bad &) { throw 1; }
  int operator()() const { return 2; }
};
int main() {
  std::function<int()> f = []() { return 42; };
  Bad g;
  try {
    f = g;
  } catch (int) {
    return f();
  }
  return 1;
}
