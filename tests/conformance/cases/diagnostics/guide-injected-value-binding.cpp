/* cf-test
purpose = "Report ambiguity between a value parameter and const lvalue reference."
clauses = ["over.match.class.deduct","over.ics.rank"]
mode = "diagnose"
code = "E.template.deduction"
*/
template <int N> struct X {
  int n = N;
  template <class A> X(A &&) {}
};
X(const int &) -> X<1>;
X(int) -> X<2>;
int main() {
  int n = 0;
  X x(n); // cf-fail
  return x.n;
}
