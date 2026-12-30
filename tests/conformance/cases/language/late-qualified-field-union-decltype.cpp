/* cf-test
purpose = "Retain the declared type of an injected member."
clauses = ["expr.prim.id", "class.union.anon"]
mode = "run"
result = 42
*/
template<class T> struct K {
  using R = decltype(T::x);
};
struct A {
  union {
    int x;
    long y;
  };
};
int main() { return sizeof(K<A>::R) == sizeof(int) ? 42 : 0; }
