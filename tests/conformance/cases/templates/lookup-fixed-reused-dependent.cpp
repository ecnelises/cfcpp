/* cf-test
purpose = "A no-op cast to a fixed reference cannot change later uses of the original dependent operand."
clauses = ["temp.dep.candidate", "expr.static.cast"]
mode = "run"
result = 42
*/
namespace N {
struct R {};
int read(const R &) { return 42; }
} // namespace N
template<class T> int f(T &r) {
  (void)static_cast<N::R &>(r);
  return read(r);
}
namespace N {
int read(R &) { return 17; }
} // namespace N
int main() {
  N::R r;
  return f<N::R>(r) == 17 ? 42 : 1;
}
