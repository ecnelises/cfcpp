/* cf-test
purpose = "Use the same packs in an out-of-class member template definition."
clauses = ["temp.variadic", "temp.mem"]
mode = "run"
result = 42
*/
template<class... U> struct A {
  template<class... V> int eval(V... v);
};
template<class... U> template<class... V> int A<U...>::eval(V... v) {
  return ((sizeof(U) + sizeof(V)) + ... + 30);
}
int main() { return A<int, short>{}.eval(short(), 2); }
