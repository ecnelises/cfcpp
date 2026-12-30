/* cf-test
purpose = "An enumerator is not an object whose address can be taken."
clauses = ["basic.lookup.qual", "expr.unary.op"]
mode = "diagnose"
code = "E.sema"
*/
enum class Color : unsigned { red = 42, blue = 0 };
template<class T> auto f() { return &T::red; } // cf-fail
int main() {
  f<Color>();
  return 42;
}
