/* cf-test
purpose = "A function returning a fixed reference has no dependent arguments."
clauses = ["temp.dep.candidate", "temp.dep.expr"]
mode = "run"
result = 42
*/
namespace N {
struct R {};
int read(const R &) { return 42; }
} // namespace N
N::R x;
N::R &ref() { return x; }
template<class T> int f() { return read(ref()); }
namespace N {
int read(R &) { return 17; }
} // namespace N
int main() {
  N::R r;
  return f<int>() == 42 ? 42 : 1;
}
