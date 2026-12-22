/* cf-test
purpose = "An unqualified call finds a hidden friend through its associated class."
clauses = ["basic.lookup.argdep","class.friend"]
mode = "run"
result = 42
*/
namespace data {
struct N {
    int value;
    friend int read(N n) { return n.value; }
};
}
int main() { return read(data::N{42}); }
