/* cf-test
purpose = "A partially supplied template-id permits deduction from the destination even with another fully bound pattern."
clauses = ["over.over", "temp.deduct.funcaddr", "temp.arg.explicit"]
mode = "run"
result = 42
*/
struct Box {
  template<class T> int get(int) { static_assert(sizeof(T) == 0); return 0; }
  template<class T, class U> int get(U*) { return 42; }
};
int main() {
  int (Box::*p)(long*) = &Box::get<int>;
  Box b;
  return (b.*p)(nullptr);
}
