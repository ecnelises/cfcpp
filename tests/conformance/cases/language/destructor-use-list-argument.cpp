/* cf-test
purpose = "Materialize a class by list-initializing a reference parameter."
clauses = ["dcl.init.list","class.temporary"]
mode = "run"
result = 42
*/
int total;
template <class T> struct X {
  int n;
  X(int i) : n(i) {}
  ~X() { total += n; }
};
void f(const X<int> &) {}
int main() {
  f({42});
  return total;
}
