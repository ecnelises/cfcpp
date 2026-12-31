/* cf-test
purpose = "Make a string in a free template available to constant evaluation."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
struct X;
template<class T> constexpr int f(int n) { return "X"[0] - 46; }
int test() {
  constexpr int v = f<X>(2);
  static_assert(v == 42);
  return v;
}
struct X {
  int v;
};
int main() { return test(); }
