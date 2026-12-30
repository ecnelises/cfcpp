/* cf-test
purpose = "Specialize a named co_await operator."
clauses = ["temp.expl.spec", "over.oper"]
mode = "run"
result = 42
*/
template<class T> struct Box {
  int operator co_await() const { return 1; }
};
template<> int Box<int>::operator co_await() const { return 42; }
int main() {
  Box<int> x;
  return x.operator co_await();
}
