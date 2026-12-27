/* cf-test
purpose = "A nested non-template class needs no separate specialization head when specializing its member function template."
clauses = ["temp.expl.spec", "temp.deduct.decl", "temp.mem"]
mode = "run"
result = 42
*/
template<class T> struct A {
  struct B {
    template<class U> int f(U n) { return 0; }
  };
};
template<> template<> int A<int>::B::f<int>(int n) { return n; }
int main() { return A<int>::B{}.f(42); }
