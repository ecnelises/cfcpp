/* cf-test
purpose = "Leave the shadowing alias behind when exiting a block"
clauses = ["namespace.alias"]
mode = "run"
result = 42
*/
namespace N {
int n = 40;
}
namespace M {
int n = 2;
}
namespace P = N;
int main() {
  int x;
  {
    namespace P = M;
    namespace Q = P;
    x = Q::n;
  }
  return x + P::n;
}
