/* cf-test
purpose = "Use direct initialization in an out-of-class member template definition."
clauses = ["class.static.data", "dcl.init"]
mode = "run"
result = 42
*/
struct X {
  template<class T> static T v;
};
template<class U> U X::v(42);
int main() { return X::v<int>; }
