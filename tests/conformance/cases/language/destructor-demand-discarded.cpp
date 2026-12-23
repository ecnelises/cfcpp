/* cf-test
purpose = "Destroy a discarded temporary specialization."
clauses = ["temp.inst","class.dtor"]
mode = "run"
result = 42
*/
int total;
template <class T> struct X {
  int n;
  ~X() { total += n; }
};
int main() {
  X<int>{42};
  return total;
}
