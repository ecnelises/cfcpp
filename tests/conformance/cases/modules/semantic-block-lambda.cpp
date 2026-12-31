/* cf-test
purpose = "Use types formed in the enclosing block after the lambda has acquired its own function parameters."
clauses = ["module.import", "dcl.typedef", "expr.prim.lambda", "dcl.type.decltype", "temp.inst"]
units = ["units/semantic_block_lambda.cppm"]
mode = "run"
result = 42
*/
import semantic_block_lambda;
static_assert(capture_type(1) == 42);
static_assert(update(40) == 42);
static_assert(nested(40) == 42);
static_assert(hide(38) == 42);
int main() { return nested(update(38)); }
