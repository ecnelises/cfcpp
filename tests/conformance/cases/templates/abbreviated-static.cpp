/* cf-test
purpose = "An out-of-class definition preserves the static member declaration."
clauses = ["dcl.fct", "temp.mem", "temp.over.link"]
mode = "run"
result = 42
*/
struct Counter { static int twice(auto); };
template<class T> int Counter::twice(T x) { return 2 * x; }
int main() { return Counter::twice(21); }
