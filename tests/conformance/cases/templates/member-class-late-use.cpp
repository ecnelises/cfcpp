/* cf-test
purpose = "An instantiated class retains the out-of-class member definitions of its nested classes."
clauses = ["temp.inst", "temp.mem.class"]
mode = "run"
result = 42
*/
template<class T> struct A {
  struct B { T f(); };
};
template<class T> T A<T>::B::f() { return 42; }
A<int> a;
int main() { return A<int>::B{}.f(); }
