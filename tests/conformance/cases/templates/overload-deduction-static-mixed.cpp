/* cf-test
purpose = "Exclude the implicit object member for a pointer pattern."
clauses = ["over.over", "class.static.mfct"]
mode = "run"
result = 42
*/
struct A {
  static int f(int x) { return x + 1; }
  char f(char);
};
template<class T> int g(T (*p)(T)) { return p(41); }
int main() { return g(&A::f); }
