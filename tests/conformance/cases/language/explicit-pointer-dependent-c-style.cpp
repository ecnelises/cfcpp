/* cf-test
purpose = "Preserve an explicit C-style conversion with two dependent types."
clauses = ["expr.type.conv", "expr.cast"]
mode = "run"
result = 42
*/
template<class T, class U> T convert(U u) { return (T)u; }
int main() {
  int i = 42;
  return *convert<int *>(convert<unsigned long long>(&i));
}
