/* cf-test
purpose = "Invoke each element destructor on array deletion."
clauses = ["temp.inst","class.dtor"]
mode = "run"
result = 42
hosted = true
*/
int total;
template <class T> struct X {
  int n;
  ~X() { total += n; }
};
int main() {
  auto p = new X<int>[2]{{20}, {22}};
  delete[] p;
  return total;
}
