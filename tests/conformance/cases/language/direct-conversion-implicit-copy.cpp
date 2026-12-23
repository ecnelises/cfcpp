/* cf-test
purpose = "A const reference result can supply an implicit copy."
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
  Target t{42};
  operator const Target &() const { return t; }
};
int main() {
  Source s;
  Target t(s);
  return t.x;
}
