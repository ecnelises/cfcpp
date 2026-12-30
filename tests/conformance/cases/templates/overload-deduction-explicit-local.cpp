/* cf-test
purpose = "Resolve an explicit local type alias before the trial."
clauses = ["temp.arg.explicit"]
mode = "run"
result = 42
*/
int f(int n) { return n + 1; }
char f(char n) { return 0; }
template<class A, class T> int g(T (*p)(A)) { return p(41); }
int main() {
  using Int = int;
  return g<Int>(f);
}
