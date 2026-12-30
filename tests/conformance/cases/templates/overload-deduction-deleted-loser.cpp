/* cf-test
purpose = "Avoid requiring a deleted function that failed trial deduction."
clauses = ["temp.deduct.call", "dcl.fct.def.delete"]
mode = "run"
result = 42
*/
int f(int x) { return x + 1; }
int f(char) = delete;
template<class T> int g(T (*p)(T)) { return p(41); }
int main() { return g(f); }
