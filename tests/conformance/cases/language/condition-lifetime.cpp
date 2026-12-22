/* cf-test
purpose = "Each decision object survives continue and the for increment and is destroyed on all exits, including the final failed test."
clauses = ["stmt.while","stmt.for","stmt.pre","class.dtor"]
mode = "run"
result = 42
*/
struct Guard {
    int* live;
    int* total;
    int n;
    Guard(int* l, int* t, int count) : live(l), total(t), n(count) { ++*l; }
    explicit operator bool() const { return n != 0; }
    ~Guard() { --*live; ++*total; }
};
int main() {
    int live = 0, total = 0, step = 0;
    for (int i = 3; Guard g{&live, &total, i}; step += live, --i) {
        if (live != 1 || g.n != i) return 1;
        if (i == 2) continue;
    }
    if (live || total != 4 || step != 3) return 2;
    while (Guard g = Guard{&live, &total, 1}) {
        if (live != 1) return 3;
        break;
    }
    return !live && total == 5 ? 42 : 4;
}
