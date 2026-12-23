/* cf-test
purpose = "Deduce constructor template parameters from individual list elements."
clauses = ["over.ics.list","temp.deduct.call"]
mode = "run"
result = 42
*/
struct A {
  template <class T> A(T, T) {}
};
struct B {
  template <class T> B(T *, T) {}
};
int f(A) { return 42; }
int f(B) { return 0; }
int main() { return f({1, 2}); }
