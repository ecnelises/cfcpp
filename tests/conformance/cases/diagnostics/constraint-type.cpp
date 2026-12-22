/* cf-test
purpose = "An atomic constraint is required to have boolean type without contextual conversion"
clauses = ["temp.constr.atomic"]
mode = "diagnose"
code = "E.constraint.type"
*/
template <class T>
concept Bad = sizeof(T); // cf-fail
static_assert(Bad<int>);
int main() { return 42; }
