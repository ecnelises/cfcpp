/* cf-test
purpose = "Construct an immovable mapped value only on success."
clauses = ["map.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
struct X {
  static inline int created;
  int n;
  X(int i, int j) : n(i + j) { ++created; }
  X(const X &) = delete;
};
int main() {
  std::map<int, X> m;
  m.try_emplace(1, 20, 22);
  m.try_emplace(1, 10, 1);
  return X::created == 1 ? m.at(1).n : 1;
}
