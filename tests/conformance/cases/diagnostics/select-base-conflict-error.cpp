/* cf-test
purpose = "Diagnose conflicting deductions with a matching explicit prefix."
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
struct D : B<1, A>, B<1, C> {};
template<int I, class T> int read(B<I, T> *) { return T::value; }
int main() {
  D d;
  return read<1>(&d); // cf-fail
}
