/* cf-test
purpose = "Store a pending out-of-class member separately for each enclosing class specialization."
clauses = ["temp.inst", "temp.mem.class"]
mode = "run"
result = 42
*/
template<class T> struct A {
  struct B { static_assert(sizeof(T) > 1); int f(); };
};
template<class T> int A<T>::B::f() { return 21; }
A<char> a;
int main() { return A<int>::B{}.f() * 2; }
