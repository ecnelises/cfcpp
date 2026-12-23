/* cf-test
purpose = "Propagate the comparator exception from erasing a key."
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
  std::multiset<int, F> s({20, 22}, F{&b});
  b = true;
  try {
    s.erase(22);
    return 1;
  } catch (int) {
  }
  b = false;
  return s.size() == 2 ? *s.begin() + *s.rbegin() : 0;
}
