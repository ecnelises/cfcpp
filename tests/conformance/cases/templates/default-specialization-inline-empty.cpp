/* cf-test
purpose = "Declare an inline empty variable template."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct Empty {};
template<class T> inline constexpr Empty<T> empty;
int main() { return sizeof(empty<int>) * 42; }
