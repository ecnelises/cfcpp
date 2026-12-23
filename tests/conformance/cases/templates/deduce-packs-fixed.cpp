/* cf-test
purpose = "Deduce a fixed template parameter following a type pack"
clauses = ["temp.deduct.call","temp.variadic"]
mode = "run"
result = 42
hosted = false
*/
template <class... T, class U> constexpr int f(U x, T... args) {
  return x + (args + ... + 0);
}
int main() { return f(20, 19, 3); }
