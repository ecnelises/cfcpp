/* cf-test
purpose = "The declaration interpretation wins for a parenthesized identifier, while member access requires a temporary object expression."
clauses = ["stmt.ambig","expr.type.conv","dcl.meaning"]
mode = "run"
result = 42
*/
struct Box {
    int value;
    explicit Box(int i) : value(i) {}
    void add(int &i) const { i += value; }
};
int main() {
    int (x);
    x = 20;
    Box(x).add(x);
    Box(2).add(x);
    return x;
}
