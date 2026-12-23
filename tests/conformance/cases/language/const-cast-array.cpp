/* cf-test
purpose = "Materialize a temporary array in a cast to an rvalue reference."
clauses = ["expr.const.cast"]
mode = "run"
result = 42
*/
using A = int *[3];
using CA = const int *const[3];
int main() {
  A &&result = const_cast<A &&>(CA{});
  return result[0] ? 1 : 42;
}
