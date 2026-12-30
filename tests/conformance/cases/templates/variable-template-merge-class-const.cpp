/* cf-test
purpose = "Supply the initializer for a const member at its definition."
clauses = ["class.static.data", "dcl.type.cv"]
mode = "run"
result = 42
*/
struct X {
  template<class T> static const T v;
};
template<class U> const U X::v = 42;
int main() { return X::v<int>; }
