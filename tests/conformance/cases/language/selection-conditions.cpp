/* cf-test
purpose = "Nested calls in an initializer do not end the selection condition and both declared names remain in scope."
clauses = ["stmt.if","stmt.switch","stmt.pre"]
mode = "run"
result = 42
*/
int plus(int i) { return i + 1; }
int main() {
    int result = 0;
    if (int i = plus(plus(18)); int j = plus(i)) {
        result = i + j;
    }
    switch (int i = plus(0); int j{plus(i)}) {
        case 2: return result + j - i;
        default: return 1;
    }
}
