/* cf-test
purpose = "The member target supplies missing parameters after an explicit prefix."
clauses = ["over.over", "temp.deduct.funcaddr", "temp.arg.explicit"]
mode = "run"
result = 42
*/
struct Box {
  template<class R, class T> R get(T v) { return v + 2; }
};
int main() {
  int (Box::*p)(long) = &Box::get<int>;
  Box b;
  return (b.*p)(40);
}
