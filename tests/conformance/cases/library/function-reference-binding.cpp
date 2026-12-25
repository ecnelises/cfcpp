/* cf-test
purpose = "Moving a large closure into function preserves a by-reference capture beside a non-trivial value capture"
clauses = ["func.wrap.func.con", "class.copy.ctor", "expr.prim.lambda.capture"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
#include <utility>
struct Output { int values[120]; };
int main() {
  Output out{};
  std::function<void(int)> sink = [](int) {};
  sink = [&, previous = std::move(sink)](int n) {
    out.values[119] = n;
    if (previous) previous(n);
  };
  sink(42);
  return out.values[119];
}
