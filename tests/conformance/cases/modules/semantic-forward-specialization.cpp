/* cf-test
purpose = "An explicit specialization can complete a class whose primary is only declared in the interface."
clauses = ["module.interface", "module.import", "temp.inst"]
units = ["units/semantic_forward_specialization.cppm"]
mode = "run"
result = 42
*/
import semantic_forward_specialization;
static_assert(Sized<int> && !Sized<double>);
int main() { Box<int> b{42}; return b.value; }
