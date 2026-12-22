/* cf-test
purpose = "A conversion yielding a prvalue becomes a candidate for direct binding to a const lvalue reference under the revised C++26 candidate-set wording."
clauses = ["dcl.init.ref","over.match.ref"]
mode = "diagnose"
[cxx20]
code = "E.type.reference"
[cxx23]
code = "E.type.reference"
[cxx26]
mode = "run"
result = 42
*/
struct Explicit {
    explicit operator int() const { return 42; }
};
int main() {
    const int& n(Explicit{}); // cf-fail
    return n;
}
