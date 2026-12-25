/* cf-test
purpose = "A static overload with a different parameter does not hide a matching member template."
clauses = ["over.over", "temp.deduct.funcaddr"]
mode = "run"
result = 42
*/
struct Box {
  static int get(long) { return 1; }
  template<class T> int get(T v) { return v + 2; }
};
int main() {
  int (Box::*p)(int) = &Box::get;
  Box b;
  return (b.*p)(40);
}
