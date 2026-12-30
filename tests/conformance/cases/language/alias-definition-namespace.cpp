/* cf-test
purpose = "Place an unnamed record alias in a namespace."
clauses = ["dcl.typedef"]
mode = "run"
result = 42
*/
namespace N {
using A = struct {
  int x;
};
} // namespace N
int main() {
  N::A a{42};
  return a.x;
}
