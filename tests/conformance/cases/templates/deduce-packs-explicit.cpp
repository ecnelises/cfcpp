/* cf-test
purpose = "Explicit arguments extend the first pack while the next parameter is deduced"
clauses = ["temp.deduct.call","temp.variadic"]
mode = "run"
result = 42
hosted = false
*/
template <class... T, class U> constexpr int f(U x, T... args) {
  return sizeof...(T) + x;
}
int main() { return f<int, char>(40, 0, 'z'); }
