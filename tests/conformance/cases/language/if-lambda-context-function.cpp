/* cf-test
purpose = "Discard the dependent branch inside an instantiated constexpr function."
clauses = ["stmt.if", "dcl.constexpr"]
mode = "run"
result = 42
*/
struct Big {
  int data;
};
template<class T> constexpr int f() {
  return [] {
    if constexpr (sizeof(T) == 1)
      return T::absent;
    else
      return 42;
  }();
}
int main() { return f<Big>(); }
