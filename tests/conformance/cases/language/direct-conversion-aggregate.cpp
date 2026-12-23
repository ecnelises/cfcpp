/* cf-test
purpose = "Consider the implicit copy candidate before falling back to parenthesized aggregate initialization."
clauses = ["over.match.ctor","over.match.copy"]
mode = "run"
result = 42
hosted = false
*/
struct Target {
  int x;
};
struct Source {
  operator Target() const { return Target{42}; }
};
int main() {
  Source s;
  Target t(s);
  return t.x;
}
