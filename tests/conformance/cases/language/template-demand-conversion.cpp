/* cf-test
purpose = "Look up an explicit conversion in the instantiated class."
clauses = ["temp.inst","class.conv.fct"]
mode = "run"
result = 42
*/
template <class T> struct A {
  int n;
  explicit operator int() const { return n; }
};
int get(const A<int> &a) { return int(a); }
int main() {
  A<int> a{42};
  return get(a);
}
