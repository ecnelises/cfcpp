/* cf-test
purpose = "Reach both sides of a recursive pair of member functions."
clauses = ["temp.inst", "expr.const"]
mode = "run"
result = 42
*/
struct X;
template<class T> struct A {
  static constexpr int one(int i) { return i ? two(i - 1) : 42; }
  static constexpr int two(int i) { return i ? one(i - 1) : 42; }
};
int test() {
  constexpr int n = A<X>::one(3);
  return n;
}
int main() { return test(); }
