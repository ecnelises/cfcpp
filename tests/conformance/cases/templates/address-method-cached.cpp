/* cf-test
purpose = "A previous direct call never fixes the specialization selected by a later address target."
clauses = ["over.over", "temp.inst", "temp.deduct.funcaddr"]
mode = "run"
result = 42
*/
struct Box {
  template<class T> int size(T) { return sizeof(T); }
};
int main() {
  Box b;
  int first = b.size(0);
  int (Box::*p)(long) = &Box::size;
  return first == sizeof(int) && (b.*p)(0) == sizeof(long) ? 42 : 0;
}
