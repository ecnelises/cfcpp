/* cf-test
purpose = "A failed substitution in an atomic constraint does not invalidate the whole disjunction"
clauses = ["temp.constr.op","temp.constr.atomic"]
mode = "run"
result = 42
*/
template <class T>
concept Yes = T::value || (sizeof(T) == 4);
static_assert(Yes<int>);
int main() { return 42; }
