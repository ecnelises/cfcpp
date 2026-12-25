/* cf-test
purpose = "The destination supplies the argument of a member function template."
clauses = ["over.over", "temp.deduct.funcaddr"]
mode = "run"
result = 42
*/
struct Box {
  template<class T> int get(T v) { return v + 2; }
};
int main() {
  int (Box::*p)(long) = &Box::get;
  Box b;
  return (b.*p)(40);
}
