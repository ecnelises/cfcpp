/* cf-test
purpose = "Force layout through a dereferenced pointer to array."
clauses = ["temp.inst", "expr.sizeof"]
mode = "diagnose"
code = "E.static_assert"
*/
template<class T> struct Box {
  static_assert(sizeof(T) != 4); // cf-fail
  T data;
};
using A = Box<int>[2];
static_assert(sizeof(*static_cast<A *>(nullptr)) > 0);
int main() { return 42; }
