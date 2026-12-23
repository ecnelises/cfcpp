/* cf-test
purpose = "Destroy a class prvalue from an explicit cast expression."
clauses = ["expr.cast","class.temporary"]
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
  (X<int>)42;
  return total;
}
