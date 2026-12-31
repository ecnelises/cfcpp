/* cf-test
purpose = "Keep built-in conversions for different classes with no common class type."
clauses = ["expr.cond", "over.built"]
mode = "run"
result = 42
*/
struct S {
  operator int() const { return 42; }
};
struct T {
  operator int() const { return 42; }
};
int main() { return true ? S{} : T{}; }
