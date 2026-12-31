/* cf-test
purpose = "Carry a constant parameter through two dependent defaults."
clauses = ["temp.deduct.partial"]
mode = "run"
result = 42
*/
template<int I, int J = I, int K = J> struct Box {};
template<int I, int J> int pick(Box<I, J, J>) { return 1; }
template<int I> int pick(Box<I>) { return 42; }
int main() { return pick(Box<1>{}); }
