/* cf-test
purpose = "Parse a braced conversion after a globally disambiguated template-id."
clauses = ["basic.lookup.qual", "expr.type.conv"]
mode = "run"
result = 42
*/
template<class> struct A {
  int x = 42;
};
int main() { return ::template A<int>{}.x; }
