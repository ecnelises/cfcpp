/* cf-test
purpose = "Select a base through its injected template name."
clauses = ["expr.ref", "basic.lookup.qual", "temp.local"]
mode = "run"
result = 42
*/
template <class T> struct Base {
  int f() { return 42; }
};
struct X : Base<int> {};
int main() {
  X x;
  return x.Base<int>::f();
}
