/* cf-test
purpose = "Decomposing an array by value creates a copy of each element."
clauses = ["dcl.struct.bind"]
mode = "run"
result = 42
*/
int main() {
    int original[] = {1, 2};
    auto [a, b] = original;
    a = 40;
    return original[0] == 1 ? a + b : 0;
}
