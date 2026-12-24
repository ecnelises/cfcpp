/* cf-test
purpose = "Form an implicit deduction guide with attributed parameters."
clauses = ["temp.deduct.call", "over.match.class.deduct"]
mode = "run"
result = 42
*/
template <class T> struct A {
  T n;
  A(T x [[maybe_unused]]) : n(x) {}
};
int main() {
  A a(42);
  return a.n;
}
