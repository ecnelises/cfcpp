/* cf-test
purpose = "Nested aliases retain independent type and value defaults even when parameter names overlap."
clauses = ["temp.arg.nontype", "temp.param", "temp.alias"]
mode = "run"
result = 42
*/
template<class T, int N> struct Block { T data[N]; };
template<int N, class T = char, int Count = N + 2> using Inner = Block<T, Count>;
template<int Count> using Packet = Inner<2 * Count>;
int main() { return sizeof(Packet<20>); }
