/* cf-test
purpose = "Lookup through a type alias instantiates the enclosing class."
clauses = ["temp.inst","class.member.lookup"]
mode = "run"
result = 42
*/
template <class T> struct Host {
  using MyT = T;
  static constexpr int n = 42;
};
using Alias = Host<int>;
static_assert(Alias::n == 42);
int main() {
  Alias::MyT n = 42;
  return n;
}
