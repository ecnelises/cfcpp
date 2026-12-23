/* cf-test
purpose = "Functional notation considers an explicit conversion to the destination."
clauses = ["over.match.ctor","over.match.copy"]
mode = "run"
result = 42
hosted = false
*/
struct Target {
  int x;
  Target(int n) : x(n) {}
};
struct Source {
  explicit operator Target() const { return Target{42}; }
};
int main() { return Target(Source{}).x; }
