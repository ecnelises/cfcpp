/* cf-test
purpose = "Bind a member alias to the type of a field of a later class."
clauses = ["expr.prim.id", "dcl.type.decltype"]
mode = "run"
result = 42
*/
template<class T> struct K {
  using R = decltype(T::x);
};
struct A {
  int x;
};
int main() { return sizeof(K<A>::R) == sizeof(int) ? 42 : 0; }
