/* cf-test
purpose = "An explicit empty argument list admits fixed function template deduction."
clauses = ["temp.dep.candidate", "temp.dep.expr"]
mode = "run"
result = 42
*/
namespace N {
struct R {};
int read(const R &) { return 42; }
} // namespace N
template<class U> U &swap(U &r) { return r; }
template<class T> int f(N::R &r) { return read(swap<>(r)); }
namespace N {
int read(R &) { return 17; }
} // namespace N
int main() {
  N::R r;
  return f<int>(r) == 42 ? 42 : 1;
}
