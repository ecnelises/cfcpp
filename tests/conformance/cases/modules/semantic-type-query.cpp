/* cf-test
purpose = "Query a substituted array bound, qualified pointer, reference and nested member type."
clauses = ["module.interface", "module.import", "expr.sizeof", "expr.alignof"]
units = ["units/semantic_type_query.cppm"]
mode = "run"
result = 42
*/
import semantic_type_query;
struct Element { using type = short; };
static_assert(Aligned<int> && Aligned<double>);
static_assert(Word<Element> && !Word<int>);
static_assert(extent<int, 4>() == 4);
int main() { return extent<double, 42>(); }
