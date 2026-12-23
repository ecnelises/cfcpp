/* cf-test
purpose = "Parenthesized aggregate initialization needs the completed members."
clauses = ["temp.inst","dcl.init"]
mode = "run"
result = 42
*/
template <class T> struct A {
  T n;
};
using X = A<int>;
int main() {
  X v(42);
  return v.n;
}
