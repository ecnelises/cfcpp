/* cf-test
purpose = "The C++23 candidate set for direct initialization of an rvalue reference admits an explicit conversion returning a matching prvalue."
clauses = ["dcl.init.ref","over.match.ref"]
mode = "diagnose"
[cxx20]
code = "E.type.reference"
[cxx23]
mode = "run"
result = 42
[cxx26]
mode = "run"
result = 42
*/
struct Explicit {
    explicit operator int() const { return 42; }
};
int main() {
    int&& n(Explicit{}); // cf-fail
    return n;
}
