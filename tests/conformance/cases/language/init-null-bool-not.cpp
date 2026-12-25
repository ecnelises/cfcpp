/* cf-test
purpose = "The operand of logical negation is contextually converted to bool."
clauses = ["expr.unary.op", "conv", "dcl.init"]
mode = "run"
result = 42
*/
int main() { return !nullptr ? 42 : 0; }
