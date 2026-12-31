/* cf-test
purpose = "Preserve character literal types across a delayed generic lambda and an enclosing local type alias."
clauses = ["module.import", "lex.ccon", "temp.inst", "expr.prim.lambda"]
units = ["units/semantic_character_lambda.cppm"]
mode = "run"
result = 42
*/
import semantic_character_lambda;
static_assert(transform(0) == 42);
static_assert(sizes(36) == 42);
int main() { return transform(sizes(36)); }
