/* cf-test
purpose = "Initialize the members of a nested class."
clauses = ["dcl.constexpr"]
mode = "run"
result = 42
*/
struct X {
  struct B {
    int n = 42;
  };
  B b;
};
template<class T> constexpr T x;
int main() { return x<X>.b.n; }
