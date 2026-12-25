/* cf-test
purpose = "Function type deduction can select a specialization through its result type"
clauses = ["temp.expl.spec", "temp.deduct.decl"]
mode = "run"
result = 42
*/
template<class T> T value();
template<> int value() { return 42; }
int main() { return value<int>(); }
