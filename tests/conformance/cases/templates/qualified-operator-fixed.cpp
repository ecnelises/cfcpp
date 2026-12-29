/* cf-test
purpose = "A concrete specialization can qualify an explicit operator call."
clauses = ["stmt.ambig"]
mode = "run"
result = 42
*/
template<class T> struct B {
  int n;
  int &operator[](int v) { return n; }
};
struct D : B<char> {
  void f() { B<char>::operator[](0) = 42; }
};
int main() {
  D d{};
  d.f();
  return d.n;
}
