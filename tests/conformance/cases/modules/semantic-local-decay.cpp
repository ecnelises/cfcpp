/* cf-test
purpose = "An imported alias supplying an array as a local parameter undergoes array-to-pointer adjustment."
clauses = ["expr.prim.req", "module.import", "temp.constr"]
units = ["units/semantic_local_decay.cppm"]
mode = "run"
result = 42
*/
import semantic_local_decay;
static_assert(Adjusted<int> && Adjusted<char> && !Adjusted<void>);
int main() { return 42; }
