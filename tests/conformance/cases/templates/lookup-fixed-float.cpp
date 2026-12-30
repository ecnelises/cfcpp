/* cf-test
purpose = "A floating point literal comparison has a fixed type."
clauses = ["temp.dep.candidate", "expr.cond"]
mode = "run"
result = 42
*/
namespace N {
struct R {};
int read(const R &) { return 42; }
} // namespace N
template<class T> int f(N::R &r) { return read((2.0 > 1.0 ? r : r)); }
namespace N {
int read(R &) { return 17; }
} // namespace N
int main() {
  N::R r;
  return f<N::R>(r) == 42 ? 42 : 1;
}
