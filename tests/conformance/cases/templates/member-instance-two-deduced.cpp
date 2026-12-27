/* cf-test
purpose = "Specializing a member template of a class template allows deduction from the function type even with both template heads empty."
clauses = ["temp.expl.spec", "temp.deduct.decl", "temp.mem"]
mode = "run"
result = 42
*/
template<class T> struct A {
  template<class U> int f(T, U) { return 0; }
};
template<> template<> int A<int>::f(int x, int y) { return x + y; }
int main() { return A<int>{}.f(40, 2); }
