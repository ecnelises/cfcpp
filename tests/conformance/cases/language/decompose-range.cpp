/* cf-test
purpose = "A reference binding inside a range-for statement designates members of each element."
clauses = ["dcl.struct.bind","stmt.ranged"]
mode = "run"
result = 42
*/
struct Pair { int x; int y; };
int main() {
    Pair pairs[] = {{3, 4}, {5, 6}};
    int sum = 0;
    for (auto& [a, b] : pairs) {
        a *= b;
        sum += a;
    }
    return pairs[0].x == 12 && pairs[1].x == 30 ? sum : 0;
}
