/* cf-test
purpose = "Leave a map unchanged when comparison throws during emplacement."
clauses = ["associative.reqmts.except"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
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
  std::map<int, int, F> s(F{&b});
  s.emplace(1, 42);
  auto i = s.begin();
  b = true;
  try {
    s.emplace(2, 3);
    return 1;
  } catch (int) {
  }
  b = false;
  return s.size() == 1 && i == s.begin() ? i->second : 1;
}
