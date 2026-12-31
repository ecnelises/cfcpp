/* cf-test
purpose = "Invoke a constexpr conversion with an incomplete class argument."
clauses = ["temp.inst", "class.conv.fct"]
mode = "run"
result = 42
*/
struct X;
template<class T> struct A {
  constexpr operator int() { return 42; }
};
int f() {
  constexpr int k = A<X>{};
  return k;
}
int main() { return f(); }
