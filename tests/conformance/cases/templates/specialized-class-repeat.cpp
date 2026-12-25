/* cf-test
purpose = "A repeated declaration of a specialized class preserves a completed definition."
clauses = ["temp.expl.spec", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct Box;
template<> struct Box<int>;
template<> struct Box<int> { int n; };
template<> struct Box<int>;
int main() { return Box<int>{42}.n; }
