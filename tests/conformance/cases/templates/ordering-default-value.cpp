/* cf-test
purpose = "Order a repeated integer argument against independent values."
clauses = ["temp.deduct.partial"]
mode = "run"
result = 42
*/
template<int I, int J = I> struct Box {};
template<int I, int J> int pick(Box<I, J>) { return 1; }
template<int I> int pick(Box<I>) { return 42; }
int main() { return pick(Box<1>{}); }
