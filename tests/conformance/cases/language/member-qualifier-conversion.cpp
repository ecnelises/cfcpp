/* cf-test
purpose = "Preserve a named conversion type following a base template qualifier."
clauses = ["expr.ref", "basic.lookup.qual", "class.conv.fct"]
mode = "run"
result = 42
*/
template <class T> struct A {
  operator T() const { return 42; }
};
struct D : A<long> {};
int main() {
  D d;
  return d.A<long>::operator long();
}
