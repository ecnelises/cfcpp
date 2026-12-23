/* cf-test
purpose = "Rank pointer qualifications in user-defined guides."
clauses = ["over.match.class.deduct","over.ics.rank"]
mode = "run"
result = 42
*/
template <int N> struct X {
  int n = N;
  template <class A> X(A &&) {}
};
X(int *) -> X<42>;
X(const int *) -> X<1>;
int main() {
  int i = 1;
  X x(&i);
  return x.n;
}
