/* cf-test
purpose = "The qualified variable template name may be parenthesized."
clauses = ["class.static.data", "dcl.meaning"]
mode = "run"
result = 42
*/
struct X {
  template<class T> static T v;
};
template<class U> U(X::v) = 42;
int main() { return X::v<int>; }
