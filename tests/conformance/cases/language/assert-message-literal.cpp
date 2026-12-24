/* cf-test
purpose = "Accept concatenated unevaluated strings."
clauses = ["dcl.pre", "expr.const"]
mode = "run"
result = 42
years = [26]
*/
static_assert(true, "hello"
                    "world");
int main() { return 42; }
