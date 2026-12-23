/* cf-test
purpose = "Extract an iterator without a key comparison."
clauses = ["associative.reqmts.except"]
mode = "run"
result = 42
hosted = true
*/
#include <set>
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
  b = true;
  auto node = s.extract(s.begin());
  b = false;
  return node.value() + *s.begin();
}
