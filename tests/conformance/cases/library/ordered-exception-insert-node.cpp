/* cf-test
purpose = "Preserve node ownership if comparison fails during insertion."
clauses = ["container.node","associative.reqmts.except"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
#include <utility>
struct F {
  bool *fail;
  bool operator()(int a, int b) const {
    if (*fail)
      throw 42;
    return a < b;
  }
};
int main() {
  bool b = false;
  std::set<int, F> s({20, 22}, F{&b});
  auto node = s.extract(s.begin());
  b = true;
  try {
    s.insert(std::move(node));
    return 1;
  } catch (int) {
  }
  b = false;
  return node && s.size() == 1 ? node.value() + *s.begin() : 1;
}
