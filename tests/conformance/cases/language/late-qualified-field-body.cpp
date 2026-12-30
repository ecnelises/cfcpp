/* cf-test
purpose = "Instantiate the qualified field in a function body."
clauses = ["expr.prim.id", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> int q() { return sizeof(T::x) == sizeof(int) ? 42 : 0; }
struct A {
  int x;
};
int main() { return q<A>(); }
