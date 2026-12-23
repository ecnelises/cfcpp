/* cf-test
purpose = "Remove a position without consulting a throwing comparator."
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
  std::multiset<int, F> s({20, 1, 22}, F{&b});
  b = true;
  s.erase(s.begin());
  b = false;
  return *s.begin() + *s.rbegin();
}
