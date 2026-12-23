/* cf-test
purpose = "Check constructor template constraints before choosing the outer function."
clauses = ["over.ics.list","temp.constr"]
mode = "run"
result = 42
*/
struct A {
  template <class T>
    requires(sizeof(T) == sizeof(int))
  A(T, T) {}
};
struct B {
  template <class T>
    requires(sizeof(T) != sizeof(int))
  B(T, T) {}
};
int f(A) { return 42; }
int f(B) { return 0; }
int main() { return f({1, 2}); }
