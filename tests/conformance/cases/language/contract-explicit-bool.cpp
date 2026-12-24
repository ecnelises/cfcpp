/* cf-test
purpose = "Contextually convert each predicate and destroy its temporaries before the next check."
clauses = ["basic.contract.eval", "stmt.contract.assert", "conv"]
mode = "run"
result = 42
years = [26]
*/
int count;
struct Test {
  explicit operator bool() const { return true; }
  ~Test() { ++count; }
};
int main() {
  contract_assert(Test{});
  contract_assert(count == 1);
  return count + 41;
}
