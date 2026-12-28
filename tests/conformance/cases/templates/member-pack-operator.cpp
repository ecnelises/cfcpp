/* cf-test
purpose = "Expand the enclosing and deduced packs in a call operator."
clauses = ["temp.variadic", "temp.mem"]
mode = "run"
result = 42
*/
template<class... U> struct A {
  template<class... V> int operator()(V...) {
    return ((sizeof(U) + sizeof(V)) + ... + 30);
  }
};
int main() { return A<int, short>{}(short(), 2); }
