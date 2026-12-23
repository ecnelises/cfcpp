/* cf-test
purpose = "Define a member template of an ordinary class."
clauses = ["temp.mem"]
mode = "run"
result = 42
*/
struct S {
  template <class U> int f(U);
};
template <class U> int S::f(U x) { return x; }
int main() {
  S s;
  return s.f(42);
}
