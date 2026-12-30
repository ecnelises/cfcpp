/* cf-test
purpose = "Keep dependence through two nested calls to a function and a function template."
clauses = ["temp.dep.candidate", "temp.dep.expr"]
mode = "diagnose"
code = "E.overload.deleted"
*/
namespace N {
struct R {};
int read(const R &) { return 42; }
} // namespace N
N::R &in(N::R &r) { return r; }
template<class U> U &wrap(U &u) { return u; }
template<class T> int f(T &r) { return read(wrap(in(r))); } // cf-fail
namespace N {
int read(R &) = delete;
}
int main() {
  N::R r;
  return f<N::R>(r);
}
