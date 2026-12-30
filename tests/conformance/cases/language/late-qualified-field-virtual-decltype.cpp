/* cf-test
purpose = "Obtain the type of a member in a shared virtual base."
clauses = ["expr.prim.id", "class.mi"]
mode = "run"
result = 42
*/
template<class T> struct K {
  using R = decltype(T::x);
};
struct B {
  int x;
};
struct L : virtual B {};
struct R : virtual B {};
struct A : L, R {};
int main() { return sizeof(K<A>::R) == sizeof(int) ? 42 : 0; }
