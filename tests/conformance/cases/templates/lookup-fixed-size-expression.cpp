/* cf-test
purpose = "A folded sizeof expression retains fixed type in a condition."
clauses = ["temp.dep.candidate", "expr.sizeof"]
mode = "run"
result = 42
*/
namespace N {
struct R {};
int read(const R &) { return 42; }
} // namespace N
template<class T> int f(N::R &r) { return read((sizeof(r) > 0 ? r : r)); }
namespace N {
int read(R &) { return 17; }
} // namespace N
int main() {
  N::R r;
  return f<N::R>(r) == 42 ? 42 : 1;
}
