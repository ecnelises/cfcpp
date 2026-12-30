/* cf-test
purpose = "Check both branches in an explicitly specialized function."
clauses = ["stmt.if", "temp.expl.spec"]
mode = "diagnose"
code = "E.lookup.name"
*/
struct Big {
  int data;
};
using T = Big;
template<class> int f();
template<> int f<Big>() {
  return [] {
    if constexpr (sizeof(T) == 1)
      return T::absent; // cf-fail
    else
      return 42;
  }();
}
int main() { return f<Big>(); }
