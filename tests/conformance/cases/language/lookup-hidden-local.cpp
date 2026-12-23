/* cf-test
purpose = "Call a local object hiding a class template."
clauses = ["basic.lookup.unqual"]
mode = "run"
result = 42
*/
template <class> struct name {};
int main() {
  auto name = [](int v) { return v; };
  return name(42);
}
