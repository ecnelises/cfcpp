/* cf-test
purpose = "A definition can omit a parameter that the inherited precondition needs."
clauses = ["dcl.contract.func", "temp.inst"]
mode = "run"
result = 42
years = [26]
*/
template <class T> int check(T value) pre(value > 0);
template <class T> int check(T) { return 42; }
int main() { return check(1); }
