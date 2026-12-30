/* cf-test
purpose = "Completing a specialization leaves the unspecified array bound unknown."
clauses = ["temp.inst", "expr.sizeof"]
mode = "diagnose"
code = "E.sema"
*/
template<class T> struct X;
using A = X<int>[];
template<class T> struct alignas(16) X {
  T n;
};
static_assert(sizeof(A) == 32); // cf-fail
int main() { return 42; }
