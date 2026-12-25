/* cf-test
purpose = "A matching ordinary member removes a template specialization from the selected set."
clauses = ["over.over", "temp.deduct.funcaddr"]
mode = "run"
result = 42
*/
struct Box {
  int get(int) { return 42; }
  template<class T> int get(T) { return 0; }
};
int main() {
  int (Box::*p)(int) = &Box::get;
  Box b;
  return (b.*p)(2);
}
