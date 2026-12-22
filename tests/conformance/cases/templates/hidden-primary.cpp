/* cf-test
purpose = "Variables and constant template parameters hide class templates of the same name during unqualified expression lookup."
clauses = ["basic.lookup.unqual","basic.scope.block","temp.param"]
mode = "run"
result = 42
*/
template<class> struct N {};
template<int N> struct Value { static constexpr int n = N; };
int main() {
    int N = 20;
    return N + Value<22>::n;
}
