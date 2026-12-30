/* cf-test
purpose = "Check the selected base after using the explicit prefix to deduce a specialization."
clauses = ["over.best.ics", "temp.deduct.call"]
mode = "diagnose"
code = "E.class.conversion"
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
struct D : private B<1, C>, B<0, A> {};
template<int I, class T> int read(B<I, T> *) { return T::value; }
template<int I> int read(...) { return 9; }
int main() {
  D d;
  return read<1>(&d); // cf-fail
}
