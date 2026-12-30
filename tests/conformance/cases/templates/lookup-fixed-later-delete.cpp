/* cf-test
purpose = "Ignore a better deleted overload for a fixed local initialized from a dependent expression."
clauses = ["temp.dep.expr", "temp.dep.candidate"]
mode = "run"
result = 42
*/
namespace N {
struct R {};
int read(const R &) { return 42; }
} // namespace N

template<class T> int f(T &t) {
  N::R local = t;
  return read(local);
}
namespace N {
int read(R &) = delete;
}
int main() {
  N::R r;
  return f(r) == 42 ? 42 : 1;
}
