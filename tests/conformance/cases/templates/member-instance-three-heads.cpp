/* cf-test
purpose = "A member function template of an inner class template can specialize the two enclosing class templates and the function."
clauses = ["temp.expl.spec", "temp.mem", "temp.deduct.decl"]
mode = "run"
result = 42
*/
template<class T> struct A {
  template<class U> struct B {
    template<class V> int f(V) { return 1; }
  };
};
template<> template<> template<> int A<int>::B<long>::f<int>(int n) {
  return n;
}
int main() {
  A<int>::B<long> b;
  return b.f(40) + b.f(9L) + A<int>::B<int>{}.f(9);
}
