/* cf-test
purpose = "Prefer a matching derived signature while retaining the other base overloads."
clauses = ["class.inhctor.init", "over.match.best"]
mode = "run"
result = 42
*/
struct Base {
  int result;
  Base(int, int add = 1) : result(add) {}
  Base(long) : result(22) {}
};
struct Derived : Base {
  using Base::Base;
  Derived(int i) : Base(i, 20) {}
};
int main() {
  Derived a(1), b(1L);
  return a.result + b.result;
}
