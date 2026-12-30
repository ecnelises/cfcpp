/* cf-test
purpose = "Default-initialize a class object in a static member template."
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
int main() { return Holder::x<int>.n; }
