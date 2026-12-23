/* cf-test
purpose = "Deduce the pointee qualification of a conversion template result"
clauses = ["temp.deduct.conv","class.conv.fct"]
mode = "run"
result = 42
hosted = false
*/
struct X {
  int x;
  template <class T> operator T *() { return &x; }
};
int main() {
  X x{42};
  const int *p = x;
  return *p;
}
