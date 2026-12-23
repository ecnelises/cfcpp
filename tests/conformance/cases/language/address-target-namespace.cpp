/* cf-test
purpose = "Resolve a namespace operator and an unrelated function template together."
clauses = ["over.over","over.match.oper"]
mode = "run"
result = 42
*/
namespace N {
struct T {
  int n;
};
int operator|(T a, int (*p)(int)) { return p(a.n); }
} // namespace N
template <class T> T add(T t) { return t + 2; }
int main() { return N::T{40} | add; }
