/* cf-test
purpose = "Destroy the object initialized by a converting return statement."
clauses = ["stmt.return","class.temporary"]
mode = "run"
result = 42
*/
int total;
template <class T> struct X {
  int n;
  X(int i) : n(i) {}
  ~X() { total += n; }
};
X<int> f() { return 42; }
int main() {
  f();
  return total;
}
