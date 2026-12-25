/* cf-test
purpose = "An explicit specialization of an empty parameter list ends at its own function body"
clauses = ["temp.expl.spec", "temp.deduct.decl"]
mode = "run"
result = 42
*/
template<class T> constexpr auto bits() -> int { return 0; }
template<> constexpr auto bits<int>() -> int { return 20; }
template<> constexpr auto bits<char>() -> int { return 22; }
inline int pass(const char* s, int* value) { return *s + *value; }
static_assert(bits<long>() == 0);
int main() {
  int result = bits<int>() + bits<char>();
  return pass("", &result);
}
