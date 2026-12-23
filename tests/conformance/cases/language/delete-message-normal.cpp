/* cf-test
purpose = "Exclude a worse deleted overload from the winning call"
clauses = ["dcl.fct.def.delete"]
mode = "run"
result = 42
*/
int f(int) = delete;
int f(double) { return 42; }
int main() { return f(1.); }
