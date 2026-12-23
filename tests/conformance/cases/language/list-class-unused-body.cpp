/* cf-test
purpose = "Avoid instantiating the body of an unusable constructor."
clauses = ["over.ics.list","temp.inst"]
mode = "run"
result = 42
*/
struct A {
  A(int, int) {}
};
struct B {
  template <class T> B(T, int *) { T::absent(); }
};
int f(A) { return 42; }
int f(B) { return 0; }
int main() { return f({1, 2}); }
