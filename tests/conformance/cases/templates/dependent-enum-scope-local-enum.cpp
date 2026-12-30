/* cf-test
purpose = "Preserve the type identity of a local scoped enumeration."
clauses = ["basic.lookup.qual"]
mode = "run"
result = 42
*/
template<class T> constexpr auto get() { return T::red; }
int main() {
  enum class Local { red = 42 };
  return int(get<Local>());
}
