/* cf-test
purpose = "Destroy the elements of an array bound to a reference parameter."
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
void f(const X<int> (&)[2]) {}
int main() {
  f({20, 22});
  return total;
}
