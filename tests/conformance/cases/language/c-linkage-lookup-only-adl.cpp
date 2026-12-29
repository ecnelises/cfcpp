/* cf-test
purpose = "Use only the associated declaration when the defining namespace is unrelated."
clauses = ["basic.lookup.argdep"]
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
int main() { return read_value(left::X{42}); }
