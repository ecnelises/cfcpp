/* cf-test
purpose = "Resolve a private constant in the specialized initializer."
clauses = ["temp.expl.spec", "basic.scope.class"]
mode = "run"
result = 42
*/
int value = 42;
struct V {
  int i;
};
template<class T> struct A {
private:
  static const int k = 42;

public:
  static int n;
};
using X = A<int>;
template<> int X::n = k;
int main() { return X::n; }
