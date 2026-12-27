/* cf-test
purpose = "A non-template member of two enclosing class templates has two specialization heads."
clauses = ["temp.expl.spec", "temp.mem"]
mode = "run"
result = 42
*/
template<class T> struct A {
  template<class U> struct B {
    int f() { return 1; }
  };
};
template<> template<> int A<int>::B<long>::f() { return 42; }
int main() { return A<int>::B<long>{}.f(); }
