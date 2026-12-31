/* cf-test
purpose = "Execute a demanded constexpr constructor that reads a string."
clauses = ["temp.inst", "class.ctor"]
mode = "run"
result = 42
*/
struct X;
template<class T> struct A {
  int v;
  constexpr A() : v("X"[0] - 46) {}
};
int f() {
  constexpr A<X> a;
  return a.v;
}
int main() { return f(); }
