/* cf-test
purpose = "Refer to the enclosing class template by its injected name."
clauses = ["dcl.init", "class.nest", "temp.local"]
mode = "run"
result = 42
*/
template<class T> struct A {
  int n;
  A(int i) : n(i) {}
  struct B {
    int f() {
      A a(42);
      return a.n;
    }
  };
};
int main() { return A<int>::B{}.f(); }
