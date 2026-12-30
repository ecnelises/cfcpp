/* cf-test
purpose = "Accept a constrained member that satisfies its requirements."
clauses = ["over.over", "temp.constr.constr"]
mode = "run"
result = 42
*/
template<class U> struct A {
  static int f(int n)
    requires(sizeof(U) == 4)
  {
    return n + 1;
  }
  static int f(char);
};
template<class T> int g(T (*p)(T)) { return p(41); }
int main() { return g(A<int>::f); }
