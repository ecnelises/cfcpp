/* cf-test
purpose = "Resolve a nested type before checking default initialization."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
struct X {
  int n = 42;
};
struct Holder {
  using type = X;
};
template<class T> constexpr typename T::type x;
int main() { return x<Holder>.n; }
