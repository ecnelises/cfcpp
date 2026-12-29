/* cf-test
purpose = "Include an ordinary using-declaration in dependent function lookup."
clauses = ["basic.lookup.argdep", "temp.dep.candidate"]
mode = "run"
result = 42
*/
namespace left {
struct X {
  int n;
};
extern "C" int read_value(X);
} // namespace left
namespace right {
extern "C" int read_value(left::X x) { return x.n; }
} // namespace right
using right::read_value;
template<class T> int get(T x) { return read_value(x); }
int main() { return get(left::X{42}); }
