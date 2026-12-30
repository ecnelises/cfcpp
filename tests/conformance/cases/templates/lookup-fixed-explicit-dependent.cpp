/* cf-test
purpose = "An explicit dependent template-id can have an empty function argument list."
clauses = ["temp.dep.candidate", "temp.dep.expr"]
mode = "run"
result = 42
*/
namespace N {
struct R {};
int read(const R &) { return 42; }
} // namespace N
N::R x;
template<class T> N::R &ref() { return x; }
template<class T> int f() { return read(ref<T>()); }
namespace N {
int read(R &) { return 17; }
} // namespace N
int main() {
  N::R r;
  return f<int>() == 17 ? 42 : 1;
}
