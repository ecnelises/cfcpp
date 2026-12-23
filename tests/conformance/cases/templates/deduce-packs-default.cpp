/* cf-test
purpose = "Apply the default of a parameter following a template parameter pack"
clauses = ["temp.param","temp.variadic"]
mode = "run"
result = 42
hosted = false
*/
template <class... T, class U = short> constexpr int f(T... args) {
  return sizeof(U) + (args + ... + 0);
}
int main() { return f(20, 20); }
