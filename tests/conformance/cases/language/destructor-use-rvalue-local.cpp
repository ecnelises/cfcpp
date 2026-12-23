/* cf-test
purpose = "Destroy a temporary bound to a local rvalue reference at scope exit."
clauses = ["dcl.init.ref","class.temporary"]
mode = "run"
result = 42
*/
int total;
template <class T> struct X {
  int n;
  X(int i) : n(i) {}
  ~X() { total += n; }
};
int main() {
  {
    X<int> &&x = 42;
    if (x.n != 42)
      return 1;
  }
  return total;
}
