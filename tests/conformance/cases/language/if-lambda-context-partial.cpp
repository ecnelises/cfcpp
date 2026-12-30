/* cf-test
purpose = "Discard a branch in a lambda declared in a partial specialization."
clauses = ["stmt.if", "temp.inst"]
mode = "run"
result = 42
*/
struct Big {
  int data;
};
template<class T> struct S;
template<class T> struct S<T *> {
  static_assert([] {
    if constexpr (sizeof(T) == 1)
      return T::absent;
    else
      return 42;
  }() == 42);
};
S<Big *> x;
int main() { return 42; }
