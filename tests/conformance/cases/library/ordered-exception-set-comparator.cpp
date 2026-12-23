/* cf-test
purpose = "Retain all keys and iterators when a single insertion comparison throws."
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
  auto i = s.begin();
  b = true;
  try {
    s.insert(1);
    return 1;
  } catch (int) {
  }
  b = false;
  return s.size() == 2 && i == s.begin() ? *i + *s.rbegin() : 1;
}
