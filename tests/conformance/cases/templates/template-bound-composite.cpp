/* cf-test
purpose = "Substitute only the enclosing type in a structural type shared with an inner parameter."
clauses = ["temp.arg.template", "temp.param"]
mode = "run"
result = 42
*/
template <class T, class U> struct Pair {
  T a;
  U b;
};
template <class T, template <class X, Pair<T, X>> class F> struct Apply {};
template <class X, Pair<int, X>> struct M {};
int main() {
  Apply<int, M> a;
  return 42;
}
