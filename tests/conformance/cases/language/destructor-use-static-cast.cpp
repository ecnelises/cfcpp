/* cf-test
purpose = "Destroy the discarded result of a static cast to a specialization."
clauses = ["expr.static.cast","class.temporary"]
mode = "run"
result = 42
*/
int total;
template <class T> struct X {
  int n;
  X(int i) : n(i) {}
  ~X() { total += n; }
};
int main() {
  static_cast<X<int>>(42);
  return total;
}
