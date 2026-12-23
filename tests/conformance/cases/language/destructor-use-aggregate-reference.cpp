/* cf-test
purpose = "Extend a temporary bound to a reference member by an aggregate list."
clauses = ["dcl.init.aggr","class.temporary"]
mode = "run"
result = 42
*/
int total;
template <class T> struct X {
  int n;
  X(int i) : n(i) {}
  ~X() { total += n; }
};
struct Y {
  const X<int> &x;
};
int main() {
  {
    Y y{42};
    if (y.x.n != 42)
      return 0;
  }
  return total;
}
