/* cf-test
purpose = "Recognize a qualified type introduced by a block namespace alias"
clauses = ["namespace.alias"]
mode = "run"
result = 42
*/
namespace N {
struct X {
  int n;
};
} // namespace N
int main() {
  namespace t = N;
  t::X p{42};
  return p.n;
}
