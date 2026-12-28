/* cf-test
purpose = "Reject the only candidate after substitution of its result packs fails."
clauses = ["temp.variadic", "temp.mem"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class A, class B> struct Pair {
  char data[sizeof(A) + sizeof(B)];
};
template<class... T> struct List {};
template<class... U> struct Left {
  template<class... V> List<Pair<U, V>...> f(V... v) { return {}; }
};
int check(List<Pair<int, short>, Pair<short, int>>) { return 42; }
int main() {
  return check(Left<int, short>{}.f(1)); // cf-fail
}
