/* cf-test
purpose = "Inspect an alias template after completing an ordinary class."
clauses = ["temp.inst", "temp.alias"]
mode = "run"
result = 42
*/
struct S;
template<class T> using A = T[2];
using B = A<S>;
struct alignas(16) S {
  int i;
};
static_assert(sizeof(B) == 2 * sizeof(S));
int main() { return 42; }
