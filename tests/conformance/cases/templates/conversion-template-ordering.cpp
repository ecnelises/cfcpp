/* cf-test
purpose = "Order conversion templates by the return pattern for a pointer target"
clauses = ["temp.deduct.conv","temp.deduct.partial"]
mode = "run"
result = 42
hosted = false
*/
struct X {
  int x;
  template <class T> operator T() { return nullptr; }
  template <class T> operator T *() { return &x; }
};
int main() {
  X x{42};
  int *p = x;
  return p ? *p : 0;
}
