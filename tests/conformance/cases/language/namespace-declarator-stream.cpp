/* cf-test
purpose = "Find the stream type in a reference parameter of a qualified operator."
clauses = ["basic.scope.namespace"]
mode = "run"
result = 42
*/
namespace N {
struct S {
  int n;
};
S &operator<<(S &, int);
} // namespace N
N::S &N::operator<<(S &s, int n) {
  s.n += n;
  return s;
}
int main() {
  N::S s{40};
  return (s << 2).n;
}
