/* cf-test
purpose = "A dependent no-op cast cannot change later uses of its fixed operand."
clauses = ["temp.dep.candidate", "expr.static.cast"]
mode = "run"
result = 42
*/
namespace N {
struct R {};
int read(const R &) { return 42; }
} // namespace N
template<class T> int f(N::R &r) {
  (void)static_cast<T &>(r);
  return read(r);
}
namespace N {
int read(R &) { return 17; }
} // namespace N
int main() {
  N::R r;
  return f<N::R>(r) == 42 ? 42 : 1;
}
