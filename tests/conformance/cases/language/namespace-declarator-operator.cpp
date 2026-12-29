/* cf-test
purpose = "Find the class operand of a qualified nonmember operator."
clauses = ["basic.scope.namespace"]
mode = "run"
result = 42
*/
namespace N {
struct X {
  int n;
};
int operator+(X, int);
} // namespace N
int N::operator+(X x, int i) { return x.n + i; }
int main() { return N::X{40} + 2; }
