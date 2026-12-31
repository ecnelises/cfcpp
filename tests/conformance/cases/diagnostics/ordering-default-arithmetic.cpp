/* cf-test
purpose = "Preserve a non-deduced addition in the abbreviated template-id."
clauses = ["temp.deduct.partial"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<int I, int J = I + 1> struct Box {};
template<int I, int J> int pick(Box<I, J>) { return 1; }
template<int I> int pick(Box<I>) { return 42; }
int main() { return pick(Box<1>{}); } // cf-fail
