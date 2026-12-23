/* cf-test
purpose = "Substitution of an invalid constant expression removes the partial specialization"
clauses = ["temp.spec.partial.match","temp.deduct.type"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.spec.match","temp.deduct.type"]
*/
template <int I, int J> constexpr int variable = 1;
template <int N> constexpr int variable<N, (6 / N)> = 42;
static_assert(variable<0, 1> == 1);
int main() { return variable<2, 3>; }
