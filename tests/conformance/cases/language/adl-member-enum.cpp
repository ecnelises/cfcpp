/* cf-test
purpose = "A member enumeration associates its containing class for friend lookup."
clauses = ["basic.lookup.argdep","class.friend"]
mode = "run"
result = 42
*/
namespace data {
struct N {
    enum class Color { gold };
    friend int read(Color c) { return 42; }
};
}
int main() { return read(data::N::Color::gold); }
