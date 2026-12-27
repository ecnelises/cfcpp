/* cf-test
purpose = "An explicit specialization can follow an abbreviated forward declaration."
clauses = ["dcl.fct", "temp.expl.spec"]
mode = "run"
result = 42
*/
int pick(auto);
template<> int pick(int y) { return y; }
int main() { return pick(42); }
