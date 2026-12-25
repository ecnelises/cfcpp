/* cf-test
purpose = "Reject a division by zero in a required default at the expression in its declaring template."
clauses = ["temp.arg.nontype", "temp.param", "expr.const", "expr.mul"]
mode = "diagnose"
code = "E.constexpr"
*/
template<int N, int K = 42 / N> struct Table {}; // cf-fail
Table<0> fail;
