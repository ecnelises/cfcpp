/* cf-test
purpose = "Do not search base classes through an extra pointer layer."
clauses = ["temp.deduct.call", "temp.deduct.type"]
mode = "diagnose"
code = "E.overload.none"
*/
struct A {
  static constexpr int value = 21;
};
struct C {
  static constexpr int value = 42;
};
template<int K, class T> struct B {
  using type = T;
};
struct D : B<0, A>, B<1, C> {};
template<int I, class T> int read(B<I, T> **) { return T::value; }
int main() {
  D *p = nullptr;
  return read<1>(&p); // cf-fail
}
