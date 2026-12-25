/* cf-test
purpose = "An empty explicit list excludes ordinary member functions from address resolution."
clauses = ["over.over", "temp.deduct.funcaddr", "temp.arg.explicit"]
mode = "run"
result = 42
*/
struct Box {
  int get(int) { return 0; }
  template<class T> int get(T) { return 42; }
};
int main() {
  int (Box::*p)(int) = &Box::get<>;
  Box b;
  return (b.*p)(2);
}
