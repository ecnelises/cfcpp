/* cf-test
purpose = "Expand a renamed enclosing parameter pack in the nested body."
clauses = ["temp.mem.class", "temp.variadic"]
mode = "run"
result = 42
*/
template<class... T> struct X {
  struct S;
};
template<class... U> struct X<U...>::S {
  int get() { return sizeof...(U); }
};
int main() { return X<int, char>::S{}.get() + 40; }
