/* cf-test
purpose = "Reject a potentially throwing match for a non-throwing parameter."
clauses = ["temp.deduct.type", "except.spec"]
mode = "diagnose"
code = "E.overload.none"
*/
int f(int n) { return n + 1; }
void f() noexcept;
template<class T> int g(T (*p)(T) noexcept) { return p(41); }
int main() { return g(f); } // cf-fail
