/* cf-test
purpose = "Discard a dependent name inside a class assertion."
clauses = ["stmt.if", "temp.inst", "expr.prim.lambda"]
mode = "run"
result = 42
*/
struct Big {
  int data;
};
template<class T> struct S {
  static_assert([] {
    if constexpr (sizeof(T) == 1)
      return T::absent;
    else
      return 42;
  }() == 42);
};
S<Big> x;
int main() { return 42; }
