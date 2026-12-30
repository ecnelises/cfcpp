/* cf-test
purpose = "Reach the matching specialization through another base."
clauses = ["temp.deduct.call", "class.derived"]
mode = "run"
result = 42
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
struct L : B<1, C> {};
struct R : B<0, A> {};
struct D : L, R {};
template<int I, class T> int read(B<I, T> *) { return T::value; }
template<int I> int read(...) { return 9; }
int main() {
  D d;
  return read<1>(&d);
}
