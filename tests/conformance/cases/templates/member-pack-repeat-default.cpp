/* cf-test
purpose = "Expand the enclosing pack twice in a default type argument."
clauses = ["temp.variadic", "temp.mem", "temp.param"]
mode = "run"
result = 42
*/
template<class... U> struct Team {
  char a[(sizeof(U) + ... + 0)];
};
template<class... U> struct A {
  template<class X = Team<U..., U...>> int eval() {
    int a[] = {sizeof(X) + 30};
    return a[0];
  }
};
int main() { return A<int, short>{}.eval(); }
