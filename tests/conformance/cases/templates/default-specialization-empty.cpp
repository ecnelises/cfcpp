/* cf-test
purpose = "Query the size of a default-initialized empty class specialization."
clauses = ["dcl.constexpr"]
mode = "run"
result = 42
*/
struct X {};
template<class T> constexpr T x;
int main() { return sizeof(x<X>) == 1 ? 42 : 1; }
