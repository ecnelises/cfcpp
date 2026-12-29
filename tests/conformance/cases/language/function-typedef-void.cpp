/* cf-test
purpose = "Use a void typedef as the sole parameter of a function."
clauses = ["dcl.fct"]
mode = "run"
result = 42
*/
typedef void Void;
int get(Void) { return 42; }
int main() { return get(); }
