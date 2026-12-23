/* cf-test
purpose = "Destroy a dynamically allocated specialization."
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
  auto p = new X<int>{42};
  delete p;
  return total;
}
