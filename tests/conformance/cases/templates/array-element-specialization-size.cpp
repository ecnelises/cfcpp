/* cf-test
purpose = "Instantiate an earlier alias after defining its element template."
clauses = ["temp.inst", "expr.sizeof"]
mode = "run"
result = 42
*/
template<class T> struct X;
using A = X<int>[2];
template<class T> struct alignas(16) X {
  T n;
};
static_assert(sizeof(A) == 32);
int main() { return 42; }
