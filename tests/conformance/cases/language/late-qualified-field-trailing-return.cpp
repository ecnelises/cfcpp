/* cf-test
purpose = "Deduce a viable overload with a dependent trailing return type."
clauses = ["expr.prim.id", "temp.deduct"]
mode = "run"
result = 42
*/
template<class T> auto q(T v) -> decltype(T::x) { return v.x; }
struct A {
  int x;
};
int main() { return q(A{42}); }
