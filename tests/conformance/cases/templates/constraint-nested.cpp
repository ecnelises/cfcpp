/* cf-test
purpose = "A nested requirement evaluates the surviving disjunct after substitution failure"
clauses = ["temp.constr.op","expr.prim.req.nested"]
mode = "run"
result = 42
*/
template <class T>
concept Yes =
    requires { requires(sizeof(typename T::type) > 0) || (sizeof(T) == 4); };
static_assert(Yes<int>);
int main() { return 42; }
