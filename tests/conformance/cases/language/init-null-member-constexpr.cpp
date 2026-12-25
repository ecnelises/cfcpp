/* cf-test
purpose = "A null member conversion in constant evaluation preserves its operand's side effects."
clauses = ["conv.mem", "expr.const"]
mode = "constexpr"
*/
struct Record {};
constexpr decltype(nullptr) empty(int& count) {
  ++count;
  return nullptr;
}
constexpr int test() {
  int calls = 0;
  int Record::* p = empty(calls);
  return p == nullptr ? calls : 0;
}
static_assert(test() == 1);
