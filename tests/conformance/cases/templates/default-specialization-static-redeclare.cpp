/* cf-test
purpose = "Preserve an in-class definition without a written initializer."
clauses = ["class.static.data"]
mode = "run"
result = 42
*/
struct X {
  int n = 42;
};
struct Holder {
  template<class T> static constexpr X x;
};
template<class T> constexpr X Holder::x;
int main() { return Holder::x<int>.n; }
