/* cf-test
purpose = "Report ambiguity between by-value and rvalue reference parameters."
clauses = ["over.match.class.deduct","over.ics.rank"]
mode = "diagnose"
code = "E.template.deduction"
*/
template <int N> struct X {
  int n = N;
  template <class A> X(A &&) {}
};
X(int &&) -> X<1>;
X(int) -> X<2>;
int main() {
  X x(1); // cf-fail
  return x.n;
}
