/* cf-test
purpose = "Resolve construction of a nested class from a member body."
clauses = ["basic.scope.temp", "class.nest"]
mode = "run"
result = 42
*/
template<class T> struct A {
  struct get {
    int x;
    get(int y) : x(y) {}
    operator int() { return x; }
  };
  int f() { return get(42); }
};
int main() { return A<int>{}.f(); }
