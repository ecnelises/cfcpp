/* cf-test
purpose = "Keep a declarator attribute out of the fictional parameter for aggregate deduction"
clauses = ["over.match.class.deduct", "dcl.attr.nouniqueaddr"]
mode = "run"
result = 42
*/
template <class T> struct Box {
  T n [[no_unique_address]];
};
int main() {
  auto value = Box{.n = 42};
  return value.n;
}
