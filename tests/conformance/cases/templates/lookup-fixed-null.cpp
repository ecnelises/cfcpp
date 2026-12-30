/* cf-test
purpose = "Preserve independence when folding a null pointer condition."
clauses = ["temp.dep.candidate", "conv.bool"]
mode = "run"
result = 42
*/
namespace N {
struct R {};
int read(const R &) { return 42; }
} // namespace N
template<class T> int f(N::R &r) { return read((nullptr ? r : r)); }
namespace N {
int read(R &) { return 17; }
} // namespace N
int main() {
  N::R r;
  return f<N::R>(r) == 42 ? 42 : 1;
}
