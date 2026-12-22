/* cf-test
purpose = "A missing dependent nested type makes just its own disjunct unsatisfied"
clauses = ["temp.constr.op","temp.constr.atomic"]
mode = "run"
result = 42
*/
template <class T>
concept Yes = (sizeof(typename T::type) > 0) || (sizeof(T) == 4);
static_assert(Yes<int>);
int main() { return 42; }
