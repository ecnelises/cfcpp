/* cf-test
purpose = "The result type of alignof stays fixed through a comparison."
clauses = ["temp.dep.candidate", "expr.alignof"]
mode = "run"
result = 42
*/
namespace N {
struct R {};
int read(const R &) { return 42; }
} // namespace N
template<class T> int f(N::R &r) { return read((alignof(T) > 0 ? r : r)); }
namespace N {
int read(R &) { return 17; }
} // namespace N
int main() {
  N::R r;
  return f<N::R>(r) == 42 ? 42 : 1;
}
