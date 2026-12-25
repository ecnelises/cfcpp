/* cf-test
purpose = "Names swapped across redeclarations leave merged integer defaults attached to the original parameter positions."
clauses = ["temp.arg.nontype", "temp.param", "temp.inst"]
mode = "run"
result = 42
*/
template<int A, int B, int C = A + B> struct Table;
template<int X, int Y = X + 2, int Z> struct Table;
using Pending = Table<20>;
template<int B, int A, int C> struct Table { static constexpr int sum = C; };
int main() {
  Pending x;
  Table<20, 22, 42> &same = x;
  return same.sum;
}
