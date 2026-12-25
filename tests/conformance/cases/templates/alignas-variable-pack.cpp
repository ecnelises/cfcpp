/* cf-test
purpose = "A variable template keeps its name after expansion or removal of the preceding alignment-specifier."
clauses = ["temp.variadic", "dcl.align"]
mode = "run"
result = 42
*/
template<int... N> alignas(N...) inline char data = 21;
int main() {
    if (reinterpret_cast<unsigned long long>(&data<4, 1, 16>) % 16)
        return 0;
    return data<> + data<4, 1, 16>;
}
