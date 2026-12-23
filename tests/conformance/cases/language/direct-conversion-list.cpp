/* cf-test
purpose = "The second phase of direct-list initialization accepts a conversion to the destination."
clauses = ["over.match.ctor","over.match.copy"]
mode = "run"
result = 42
hosted = false
*/
struct Target {
  int x;
  Target(int i) : x(i) {}
};
struct Source {
  operator Target() const { return Target{42}; }
};
int main() {
  Source s;
  Target t{s};
  return t.x;
}
