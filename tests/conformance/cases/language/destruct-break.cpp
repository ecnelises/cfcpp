/* cf-test
purpose = "Leaving a block with break destroys its automatic class objects."
clauses = ["stmt.break","stmt.jump","class.dtor"]
mode = "run"
result = 3
*/
int count;
struct Record { ~Record() { ++count; } };
int main() {
    for (int n = 0; n < 4; ++n) {
        Record r;
        if (n == 2) break;
    }
    return count;
}
