/* cf-test
purpose = "Form the array type by substituting a template argument."
clauses = ["dcl.init"]
mode = "run"
result = 42
*/
struct X {
  int n = 42;
};
template<class T> constexpr T x;
int main() { return x<X[2]>[0].n; }
