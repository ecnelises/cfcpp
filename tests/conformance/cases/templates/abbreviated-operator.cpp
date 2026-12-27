/* cf-test
purpose = "Match the complete call operator name when defining an abbreviated member out of class."
clauses = ["dcl.fct", "temp.mem", "temp.over.link"]
mode = "run"
result = 42
*/
struct Call { int operator()(auto x) const; };
int Call::operator()(auto n) const { return n; }
int main() { return Call{}(42); }
