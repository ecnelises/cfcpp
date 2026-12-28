/* cf-test
purpose = "A defined partial specialization supplies members while the imported primary remains incomplete."
clauses = ["module.interface", "module.import", "temp.inst"]
units = ["units/semantic_forward_primary.cppm"]
mode = "run"
result = 42
*/
import semantic_forward_primary;
static_assert(HasField<int *> && !HasField<int>);
int main() { Box<int *> p{42}; return p.value; }
