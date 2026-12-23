/* cf-test
purpose = "Destroy the parameter of an indirect call."
clauses = ["temp.inst","class.dtor"]
mode = "run"
result = 42
*/
int total;
template <class T> struct X {
  int n;
  ~X() { total += n; }
};
void run(X<int> x) {}
int main() {
  auto p = &run;
  p({42});
  return total;
}
