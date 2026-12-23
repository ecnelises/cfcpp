/* cf-test
purpose = "A constructor accepting the source type directly wins over a user conversion."
clauses = ["over.match.ctor","over.match.copy"]
mode = "run"
result = 42
hosted = false
*/
struct Target {
  int x;
  template <class T> Target(T) : x(42) {}
};
struct Source {
  operator Target() const { return Target{0}; }
};
int main() {
  Source s;
  Target t(s);
  return t.x;
}
