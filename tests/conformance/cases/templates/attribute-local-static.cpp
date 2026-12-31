/* cf-test
purpose = "A static local declaration keeps its storage specifier after an attribute."
clauses = ["temp.local"]
mode = "run"
result = 42
*/
template<class T> int f(T arg) {
  [[maybe_unused]] static T a = arg;
  return a;
}
int main() { return f(42); }
