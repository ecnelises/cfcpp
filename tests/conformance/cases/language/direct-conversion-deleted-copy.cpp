/* cf-test
purpose = "A destination prvalue initializes the result without invoking a deleted copy constructor."
clauses = ["over.match.ctor","over.match.copy"]
mode = "run"
result = 42
hosted = false
*/
struct Target {
  int x;
  Target(int i) : x(i) {}
  Target(const Target &) = delete;
};
struct Source {
  operator Target() const { return Target{42}; }
};
int main() {
  Source s;
  Target t(s);
  return t.x;
}
