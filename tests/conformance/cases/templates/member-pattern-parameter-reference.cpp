/* cf-test
purpose = "Reconcile a reference to a forward declared type at definition."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
template<class T> int f(struct S &, T);
struct S {
  int n;
};
template<class U> int f(S &s, U v) { return s.n + v; }
int main() {
  S s{40};
  return f(s, 2);
}
