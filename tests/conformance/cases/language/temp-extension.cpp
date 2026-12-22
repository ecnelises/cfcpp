/* cf-test
purpose = "Binding a reference to a data member extends the lifetime of the complete temporary."
clauses = ["class.temporary","dcl.init.ref"]
mode = "run"
result = 1
*/
int destroyed;
struct Hold {
    int value;
    ~Hold() { ++destroyed; }
};
int main() {
    {
        const int& v = Hold{42}.value;
        if (destroyed || v != 42) return 2;
    }
    return destroyed;
}
