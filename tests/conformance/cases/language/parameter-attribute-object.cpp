/* cf-test
purpose = "Deduce an attributed explicit object parameter."
clauses = ["temp.deduct.call", "dcl.fct"]
mode = "run"
result = 42
years = [23, 26]
*/
struct S {
  int n;
  template <class Self> int get([[maybe_unused]] this Self &s) { return s.n; }
};
int main() {
  S s{42};
  return s.get();
}
