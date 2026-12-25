/* cf-test
purpose = "An out-of-class static member definition uses the declared parameter spelling in its initializer."
clauses = ["temp.local", "temp.mem", "class.static.data"]
mode = "run"
result = 42
*/
struct Base { static constexpr int V = 42; };
template<int N> struct D : Base { static int value; };
template<int V> int D<V>::value = V;
int main() { return D<1>::value; }
