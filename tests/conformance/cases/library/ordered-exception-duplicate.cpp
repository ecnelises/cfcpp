/* cf-test
purpose = "Avoid invoking a throwing constructor on a duplicate key."
clauses = ["map.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
struct X {
  int n;
  X(int i) : n(i) {
    if (i < 0)
      throw 1;
  }
};
int main() {
  std::map<int, X> m;
  m.try_emplace(1, 42);
  auto r = m.try_emplace(1, -1);
  return !r.second ? r.first->second.n : 1;
}
