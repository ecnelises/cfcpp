/* cf-test
purpose = "Constraint ordering breaks a tie between matching member function templates."
clauses = ["over.over", "temp.constr.order", "temp.func.order"]
mode = "run"
result = 42
*/
struct Box {
  template<class T> int get(T) { return 0; }
  template<class T> requires (sizeof(T) > 1)
  int get(T) { return 42; }
};
int main() {
  int (Box::*p)(int) = &Box::get;
  Box b;
  return (b.*p)(1);
}
