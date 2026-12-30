/* cf-test
purpose = "Deduce a callback from qualified static member names."
clauses = ["over.over", "class.static.mfct"]
mode = "run"
result = 42
*/
struct A {
  static int f(int x) { return x + 1; }
  static int f(char);
};
template<class T> int g(T (*p)(T)) { return p(41); }
int main() { return g(A::f); }
