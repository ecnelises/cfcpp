/* cf-test
purpose = "Construct an inherited member class in a braced conversion."
clauses = ["temp.names", "expr.type.conv"]
mode = "run"
result = 42
*/
struct Base {
  template<class> struct A {
    int x = 42;
  };
};
struct S : Base {};
int main() { return S::template A<int>{}.x; }
