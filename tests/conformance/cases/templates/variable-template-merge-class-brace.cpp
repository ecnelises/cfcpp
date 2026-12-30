/* cf-test
purpose = "Use the braced initializer from the out-of-class definition."
clauses = ["class.static.data", "dcl.init.list"]
mode = "run"
result = 42
*/
struct X {
  template<class T> static T v;
};
template<class U> U X::v{42};
int main() { return X::v<int>; }
