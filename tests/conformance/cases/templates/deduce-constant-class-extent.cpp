/* cf-test
purpose = "Use the size type for a constant parameter deduced only from an array extent."
clauses = ["temp.deduct.type", "temp.type"]
mode = "run"
result = 42
*/
template<class> struct Width {
  static constexpr int value = 1;
};
template<class T, T N> struct Width<int[N]> {
  static constexpr int value = sizeof(T) == sizeof(decltype(sizeof 1)) ? N : 1;
};
int main() { return Width<int[42]>::value; }
