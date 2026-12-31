/* cf-test
purpose = "Reject a repeated definition after inline namespace injection."
clauses = ["temp.spec"]
mode = "diagnose"
code = "E.template.redecl"
*/
int answer() { return 11; }
inline namespace N {
int answer() { return 42; }
template<class> struct P {};
} // namespace N
template<class U> struct P<U *> {};
template<class W> struct N::P<W *> {}; // cf-fail
int main() { return 42; }
