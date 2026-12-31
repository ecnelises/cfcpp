/* cf-test
purpose = "Match a fixed constant in a mixed type and value template-id."
clauses = ["temp.deduct.partial"]
mode = "run"
result = 42
*/
template<class T, int N = 3> struct Box {};
template<class T, int N> int pick(Box<T, N>) { return 1; }
template<class T> int pick(Box<T>) { return 42; }
int main() { return pick(Box<int>{}); }
