/* cf-test
purpose = "An extra pair of parentheses delimits the fold expression in the initializer."
clauses = ["dcl.ambig.res", "expr.prim.fold"]
mode = "run"
result = 42
*/
template<int... N> constexpr int s((0 + ... + N));
int main() { return s<20, 22>; }
