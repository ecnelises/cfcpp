/* cf-test
purpose = "Alignment on a structured binding describes the object holding the decomposed value."
clauses = ["dcl.align", "dcl.struct.bind"]
mode = "run"
result = 42
*/
struct A { char first; int second; };
int main() {
    alignas(16) auto [x, y] = A{'a', 42};
    return reinterpret_cast<unsigned long long>(&x) % 16 == 0 ? y : 0;
}
