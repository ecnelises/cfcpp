/* cf-test
purpose = "Different function parameter initializations are indeterminately sequenced, so both increments occur."
clauses = ["expr.call","intro.execution"]
mode = "run"
result = 0
*/
int add(int a, int b) { return a + b; }
int main() {
    int n = 1;
    int value = add(n++, n++);
    return n == 3 && value == 3 ? 0 : 1;
}
