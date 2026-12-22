/* cf-test
purpose = "Moving a wrapper preserves the unique owner captured by its closure"
clauses = ["func.wrap.move.ctor","func.wrap.move.inv"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <functional>
#include <memory>
int main() {
  std::move_only_function<int()> f = [p = std::make_unique<int>(42)]() {
    return *p;
  };
  auto g = std::move(f);
  return g();
}
