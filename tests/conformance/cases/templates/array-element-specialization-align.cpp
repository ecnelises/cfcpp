/* cf-test
purpose = "Obtain the alignment of a newly defined class template through an array alias."
clauses = ["temp.inst", "expr.alignof"]
mode = "run"
result = 42
*/
template<class T> struct X;
using A = X<int>[2];
template<class T> struct alignas(16) X {
  T n;
};
static_assert(alignof(A) == 16);
int main() { return 42; }
