/* cf-test
purpose = "The address of an implicit-object member specialization can use a complete argument list."
clauses = ["over.over", "temp.arg.explicit", "expr.unary.op"]
mode = "run"
result = 42
*/
struct Box {
  template<class T> int get(T v) { return v + 2; }
};
int main() {
  int (Box::*p)(int) = &Box::get<int>;
  Box b;
  return (b.*p)(40);
}
