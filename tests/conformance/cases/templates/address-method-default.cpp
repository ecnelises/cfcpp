/* cf-test
purpose = "Target deduction takes precedence over the default in a partial template-id."
clauses = ["over.over", "temp.deduct.funcaddr", "temp.arg.explicit"]
mode = "run"
result = 42
*/
struct Box {
  template<class T = int> int size(T) { return sizeof(T); }
};
int main() {
  int (Box::*p)(long) = &Box::size<>;
  Box b;
  return (b.*p)(1L) == sizeof(long) ? 42 : 0;
}
