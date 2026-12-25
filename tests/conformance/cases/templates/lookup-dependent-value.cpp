/* cf-test
purpose = "A dependent base cannot replace the class template's constant parameter."
clauses = ["temp.local", "class.member.lookup", "temp.dep.type"]
mode = "run"
result = 42
*/
template<int V> struct Base { static constexpr int N = 0; };
template<int N> struct D : Base<N> { int run() { return N; } };
int main() { D<42> d; return d.run(); }
