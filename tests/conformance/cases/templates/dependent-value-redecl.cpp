/* cf-test
purpose = "Equivalent aliases can rename parameters and introduce an intermediate alias mapping."
clauses = ["temp.arg.nontype", "temp.param", "temp.alias", "temp.over.link"]
mode = "run"
result = 42
*/
template<int N> struct Row { char data[N]; };
template<int N> using Next = Row<N + 1>;
template<int N> using Size = Next<N>;
template<int M> using Size = Row<M + 1>;
int main() { return sizeof(Size<41>); }
