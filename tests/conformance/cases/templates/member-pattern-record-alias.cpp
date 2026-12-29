/* cf-test
purpose = "Match a class result to an alias of the same class."
clauses = ["temp.over.link"]
mode = "run"
result = 42
*/
struct S {
  int n;
};
using R = S;
template<class T> R f(T);
template<class T> S f(T v) { return {v}; }
int main() { return f(42).n; }
