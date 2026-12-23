/* cf-test
purpose = "Account for a variadic constructor when ranking a list."
clauses = ["over.ics.list","temp.deduct.call"]
mode = "run"
result = 42
*/
struct A {
  template <class... Ts> A(Ts...) {}
};
struct B {
  B(int *) {}
};
int f(A) { return 42; }
int f(B) { return 0; }
int main() { return f({1, 2, 3}); }
