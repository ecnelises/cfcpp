/* cf-test
purpose = "Check the dependent name when the instantiated branch is selected."
clauses = ["stmt.if", "temp.inst"]
mode = "diagnose"
code = "E.lookup.name"
*/
struct Big {
  int data;
};
template<class T> struct S {
  static_assert([] {
    if constexpr (sizeof(T) == 1)
      return T::absent; // cf-fail
    else
      return 42;
  }() == 42);
};
S<char> x;
int main() { return 42; }
