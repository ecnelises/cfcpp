/* cf-test
purpose = "Substitute a dependent class type formed from two packs as a default."
clauses = ["temp.variadic", "temp.mem", "temp.param"]
mode = "run"
result = 42
*/
template<int... U> struct Team {
  char a[(U + ... + 0)];
};
template<class... U> struct A {
  template<class... V, class X = Team<(sizeof(U) + sizeof(V))...>>
  int eval(V... v) {
    int a[] = {sizeof(X) + 30};
    return a[0];
  }
};
int main() { return A<int, short>{}.eval(short(), 1); }
