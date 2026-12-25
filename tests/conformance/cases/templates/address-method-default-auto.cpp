/* cf-test
purpose = "A template default supplies the missing argument of an address in a placeholder context."
clauses = ["over.over", "temp.arg.explicit", "dcl.type.auto.deduct"]
mode = "run"
result = 42
*/
struct Box {
  template<class T = int> int get(T n) { return 40 + n; }
};
int main() {
  auto p = &Box::get<>;
  Box b;
  return (b.*p)(2);
}
