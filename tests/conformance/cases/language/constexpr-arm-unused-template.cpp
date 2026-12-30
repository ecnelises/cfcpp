/* cf-test
purpose = "Do not instantiate a non-constexpr function template body for a discarded call with known result."
clauses = ["basic.def.odr", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> int g(T) {
  static_assert(sizeof(T) == 0);
  return 0;
}
int main() {
  if constexpr (false)
    return g(2);
  return 42;
}
