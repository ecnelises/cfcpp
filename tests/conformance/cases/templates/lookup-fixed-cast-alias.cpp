/* cf-test
purpose = "A cast naming a dependent alias can produce the same reference type as its fixed operand."
clauses = ["temp.dep.candidate", "expr.static.cast"]
mode = "run"
result = 42
*/
namespace N {
struct R {};
int read(const R &) { return 42; }
} // namespace N
template<class T> int f(N::R &r) {
  using A = T;
  return read(static_cast<A &>(r));
}
namespace N {
int read(R &) { return 17; }
} // namespace N
int main() {
  N::R r;
  return f<N::R>(r) == 17 ? 42 : 1;
}
