/* cf-test
purpose = "Lay out nested arrays of an earlier specialization."
clauses = ["temp.inst", "dcl.array"]
mode = "run"
result = 42
*/
template<class T> struct X;
using A = X<int>[2];
using B = A[3];
template<class T> struct alignas(16) X {
  T n;
};
static_assert(sizeof(B) == 96);
int main() { return 42; }
