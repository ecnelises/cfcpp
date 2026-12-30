/* cf-test
purpose = "A redundant constexpr redeclaration retains the in-class initializer."
clauses = ["class.static.data", "dcl.constexpr"]
mode = "run"
result = 42
*/
struct X {
  template<class T> static constexpr T v = 42;
};
template<class U> constexpr U X::v;
int main() { return X::v<int>; }
