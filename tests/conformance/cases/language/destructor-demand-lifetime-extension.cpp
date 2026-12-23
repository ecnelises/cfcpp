/* cf-test
purpose = "Extend a temporary to a local const reference lifetime."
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
    const X<int> &x = X<int>{42};
  }
  return total;
}
