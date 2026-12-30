/* cf-test
purpose = "Follow built-in address and dereference operators on a non-dependent argument."
clauses = ["temp.dep.candidate", "expr.unary.op"]
mode = "run"
result = 42
*/
namespace N {
struct R {};
int read(const R &) { return 42; }
} // namespace N

template<class T> int f(N::R &r) { return read(*(&r)); }
namespace N {
int read(R &) { return 17; }
} // namespace N
int main() {
  N::R r;
  return f<int>(r) == 42 ? 42 : 1;
}
