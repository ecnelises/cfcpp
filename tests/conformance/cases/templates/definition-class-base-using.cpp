/* cf-test
purpose = "Keep a member introduced with a dependent using-declaration."
clauses = ["class.member.lookup", "temp.dep"]
mode = "run"
result = 42
*/
struct B {
  static int get(int i) { return i; }
};
template<class T> struct D : B {};
template<class T> struct A : D<T> {
  using D<T>::get;
  int f() { return get(42); }
};
int main() { return A<int>{}.f(); }
