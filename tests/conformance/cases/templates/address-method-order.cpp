/* cf-test
purpose = "A pointer parameter makes a matching member template more specialized."
clauses = ["over.over", "temp.deduct.partial", "temp.func.order"]
mode = "run"
result = 42
*/
struct Box {
  template<class T> int get(T) { return 0; }
  template<class T> int get(T*) { return 42; }
};
int main() {
  int (Box::*p)(int*) = &Box::get;
  Box b;
  return (b.*p)(nullptr);
}
