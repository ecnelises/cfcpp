/* cf-test
purpose = "Bind through a computed pointer to member exactly once."
clauses = ["stmt.dcl", "class.temporary"]
mode = "run"
result = 42
*/
int live, reads;
struct A {
  int a = 0, b = 42;
  A() { ++live; }
  ~A() { --live; }
};
auto get() {
  ++reads;
  return &A::b;
}
bool yes() { return true; }
int main() {
  static auto &&r = yes() ? A{}.*get() : A{}.a;
  if (live != 1 || reads != 1)
    return 8;
  return r;
}
