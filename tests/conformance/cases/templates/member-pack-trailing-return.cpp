/* cf-test
purpose = "Apply both pack bindings to a trailing result type."
clauses = ["temp.variadic", "temp.mem"]
mode = "run"
result = 42
*/
template<class A, class B> struct Pair {
  char data[sizeof(A) + sizeof(B)];
};
template<class... T> struct List {};
template<class... U> struct Left {
  template<class... V> auto f(V... v) -> List<Pair<U, V>...> { return {}; }
};
int check(List<Pair<int, short>, Pair<short, int>>) { return 42; }
int main() { return check(Left<int, short>{}.f(short(), 1)); }
