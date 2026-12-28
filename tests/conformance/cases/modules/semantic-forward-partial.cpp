/* cf-test
purpose = "An incomplete partial specialization blocks completion from the definition of the imported primary."
clauses = ["module.interface", "module.import", "temp.inst"]
units = ["units/semantic_forward_partial.cppm"]
mode = "run"
result = 42
*/
import semantic_forward_partial;
static_assert(Sized<int> && !Sized<int *>);
int main() { Box<int> p{42}; return p.value; }
