/* cf-test
purpose = "An attributed local can have a namespace-qualified type."
clauses = ["temp.local"]
mode = "run"
result = 42
*/
namespace N {
struct H {
  int n;
};
} // namespace N
template<class T> int f(T arg) {
  [[maybe_unused]] N::H a{arg};
  return a.n;
}
int main() { return f(42); }
