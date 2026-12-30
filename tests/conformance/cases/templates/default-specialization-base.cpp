/* cf-test
purpose = "Initialize the base subobject from its own member initializer."
clauses = ["dcl.constexpr"]
mode = "run"
result = 42
*/
struct B {
  int n = 42;
};
struct X : B {};
template<class T> constexpr T x;
int main() { return x<X>.n; }
