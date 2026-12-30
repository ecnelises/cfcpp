/* cf-test
purpose = "An enumerator is not a modifiable lvalue."
clauses = ["basic.lookup.qual"]
mode = "diagnose"
code = "E.type.modify"
*/
enum class Color : unsigned { red = 42, blue = 0 };
template<class T> int f() {
  T::red = T::blue; // cf-fail
  return 42;
}
int main() { return f<Color>(); }
