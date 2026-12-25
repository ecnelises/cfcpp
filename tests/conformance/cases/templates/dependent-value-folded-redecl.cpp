/* cf-test
purpose = "Substituting a fixed argument through an intermediate alias leaves a nondependent expression."
clauses = ["temp.arg.nontype", "temp.param", "temp.alias", "temp.type"]
mode = "run"
result = 42
*/
template<int N> struct Block { char data[N]; };
template<int N> using Next = Block<N + 1>;
template<class T> using Fixed = Next<41>;
template<class U> using Fixed = Block<42>;
int main() { return sizeof(Fixed<int>); }
