/* cf-test
purpose = "External declaration alone cannot supply the unknown bound."
clauses = ["temp.inst", "expr.sizeof"]
mode = "diagnose"
code = "E.sema"
*/
template<class T> struct X;
extern X<int> a[];
template<class T> struct alignas(16) X {
  T n;
};
static_assert(sizeof(a) == 32); // cf-fail
int main() { return 42; }
