/* cf-test
purpose = "Reconcile a by-value class parameter after completing the type."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
template<class T> int f(struct S, T);
struct S {
  int n;
};
template<class U> int f(S s, U v) { return s.n + v; }
int main() { return f(S{40}, 2); }
