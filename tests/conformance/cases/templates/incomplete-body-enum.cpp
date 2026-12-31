/* cf-test
purpose = "Select a nested enumerator through a local static assertion."
clauses = ["temp.inst", "dcl.pre"]
mode = "run"
result = 42
*/
struct X;
constexpr int k = 42;
template<class T> struct A {
  static constexpr int f() { return meaning; }
  enum { meaning = 42 };
};
int test() {
  static_assert(A<X>::f() == 42);
  return 42;
}
struct X {
  int i;
};
int main() { return test(); }
