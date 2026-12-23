/* cf-test
purpose = "Substitute a pointer to a qualified type and retain fixed argument conversions."
clauses = ["over.match.class.deduct"]
mode = "run"
result = 42
years = [23, 26]
*/
template <class T, class U> struct Base {
  U x;
  Base(T t, U u) : x(*t + u) {}
};
template <class T> struct D : Base<const T *, int> {
  using Base<const T *, int>::Base;
};
int main() {
  int n = 40;
  D d(&n, 2);
  return d.x;
}
