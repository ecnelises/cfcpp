/* cf-test
purpose = "A braced functional conversion in a parenthesized initializer cannot declare a function parameter."
clauses = ["dcl.ambig.res","dcl.init"]
mode = "run"
result = 42
*/
struct Item { int n; };
struct Box {
    int n;
    explicit Box(Item v) : n(v.n) {}
};
int main() {
    Box x(Item{20});
    int v(int(22));
    return x.n + v;
}
