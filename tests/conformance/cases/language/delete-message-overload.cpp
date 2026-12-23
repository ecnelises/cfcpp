/* cf-test
purpose = "Call a better overload when another carries a deletion reason"
clauses = ["dcl.fct.def.delete","over.match.best","cpp.predefined"]
mode = "run"
result = 42
years = [26]
*/
static_assert(__cpp_deleted_function == 202403L);
int f(double) = delete("use "
                       "whole numbers");
int f(int n) { return n; }
int main() { return f(42); }
