/* cf-test
purpose = "A converting constexpr constructor creates a class template parameter object"
clauses = ["temp.param","temp.arg.nontype"]
mode = "run"
result = 42
*/
struct Value {
  int k;
  constexpr Value(int a) : k(a + 1) {}
};
template <Value v> constexpr int read() { return v.k; }
static_assert(read<Value{41}>() == 42);
int main() { return read<41>(); }
