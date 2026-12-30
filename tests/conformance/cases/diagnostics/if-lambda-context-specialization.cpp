/* cf-test
purpose = "Check both branches in a non-templated explicit class specialization."
clauses = ["stmt.if", "temp.expl.spec"]
mode = "diagnose"
code = "E.lookup.name"
*/
struct Big {
  int data;
};
using T = Big;
template<class> struct S;
template<> struct S<Big> {
  static_assert([] {
    if constexpr (sizeof(T) == 1)
      return T::absent; // cf-fail
    else
      return 42;
  }() == 42);
};
int main() { return 42; }
