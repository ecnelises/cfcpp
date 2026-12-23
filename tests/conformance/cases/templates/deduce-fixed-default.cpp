/* cf-test
purpose = "Check an omitted template argument against the primary default."
clauses = ["temp.deduct.call", "temp.deduct.type", "temp.param"]
mode = "run"
result = 42
*/
template <class T, class V = T> struct Box {};
struct Both : Box<int, char>, Box<long long> {};
template <class T> int pick(const Box<T> &) { return int(sizeof(T)) + 34; }
int main() { return pick(Both{}); }
