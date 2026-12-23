/* cf-test
purpose = "The size of an aliased class accounts for all members."
clauses = ["temp.inst","expr.sizeof"]
mode = "run"
result = 42
*/
template <class T> struct X {
  T a, b;
};
using A = X<int>;
static_assert(sizeof(A) == 2 * sizeof(int));
int main() { return sizeof(A) == 8 ? 42 : 1; }
