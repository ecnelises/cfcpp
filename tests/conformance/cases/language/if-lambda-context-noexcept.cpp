/* cf-test
purpose = "Instantiate a lambda in a dependent exception specification."
clauses = ["stmt.if", "except.spec"]
mode = "run"
result = 42
*/
struct Big {
  int data;
};
template<class T> struct S {
  static int f() noexcept([] {
    if constexpr (sizeof(T) == 1)
      return T::absent;
    else
      return 42;
  }() == 42) {
    return 42;
  }
};
int main() { return S<Big>::f(); }
