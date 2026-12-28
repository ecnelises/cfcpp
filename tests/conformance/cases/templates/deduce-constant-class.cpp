/* cf-test
purpose = "Match structural class values by type and subobjects in a partial specialization."
clauses = ["temp.deduct.type", "temp.type"]
mode = "run"
result = 42
*/
struct A {
  int x;
};
struct B {
  int x;
};
template<class, auto> struct X {
  static constexpr int v = 2;
};
template<class T> struct X<T, A{1}> {
  static constexpr int v = 40;
};
int main() { return X<int, A{1}>::v + X<int, B{1}>::v; }
