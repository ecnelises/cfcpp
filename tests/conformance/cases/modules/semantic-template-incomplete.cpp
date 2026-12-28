/* cf-test
purpose = "A type requirement can name an incomplete class template specialization even when its size is unavailable."
clauses = ["module.interface", "module.import", "temp.inst"]
units = ["units/semantic_template_incomplete.cppm"]
mode = "run"
result = 42
*/
import semantic_template_incomplete;
static_assert(Names<int> && !Sized<int>);
int main() { return 42; }
