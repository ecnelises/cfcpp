/* cf-test
purpose = "Complete a nested class template using packs from both lexical scopes."
clauses = ["temp.variadic", "temp.mem"]
mode = "run"
result = 42
*/
template<class... U> struct A {
  template<class... V> struct B {
    int eval() { return ((sizeof(U) + sizeof(V)) + ... + 30); }
  };
};
int main() { return A<int, short>::B<int, short>{}.eval(); }
