/* cf-test
purpose = "Let an ordinary copy compete against inherited candidates."
clauses = ["over.match.class.deduct"]
mode = "run"
result = 42
years = [23, 26]
*/
template <class T> struct B {
  int x;
  B(T v) : x(v) {}
};
template <class T> struct D : B<T> {
  using B<T>::B;
};
int main() {
  D a{42};
  D b = a;
  return b.x;
}
