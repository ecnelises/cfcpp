/* cf-test
purpose = "Retain the outer template context through two closure call operators."
clauses = ["stmt.if", "expr.prim.lambda"]
mode = "run"
result = 42
*/
struct Big {
  int data;
};
template<class T> struct S {
  static_assert([] {
    return [] {
      if constexpr (sizeof(T) == 1)
        return T::absent;
      else
        return 42;
    }();
  }() == 42);
};
S<Big> x;
int main() { return 42; }
