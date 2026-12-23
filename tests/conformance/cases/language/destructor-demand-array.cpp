/* cf-test
purpose = "Destroy each specialization in an array."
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
  {
    X<int> x[] = {{20}, {22}};
  }
  return total;
}
