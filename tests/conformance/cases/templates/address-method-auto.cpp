/* cf-test
purpose = "An explicit template-id determines a pointer to member without a supplied type."
clauses = ["over.over", "temp.arg.explicit", "dcl.type.auto.deduct"]
mode = "run"
result = 42
*/
struct Box {
  template<class T> int get(T v) { return v + 2; }
};
int main() {
  auto p = &Box::get<int>;
  Box b;
  return (b.*p)(40);
}
