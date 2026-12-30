/* cf-test
purpose = "An out-of-class constexpr definition can supply the matching const member."
clauses = ["class.static.data", "dcl.constexpr"]
mode = "run"
result = 42
*/
struct X {
  template<class T> static const T v;
};
template<class U> constexpr U X::v = 42;
static_assert(X::v<int> == 42);
int main() { return X::v<int>; }
