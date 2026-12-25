/* cf-test
purpose = "An alignment-specifier on a simple-declaration applies to every declarator and to a pointer even when its pointee is incomplete."
clauses = ["dcl.align", "dcl.decl"]
mode = "run"
result = 42
*/
struct X;
int main() {
    alignas(16) char x, y;
    alignas(16) X* p = nullptr;
    auto both = reinterpret_cast<unsigned long long>(&x) | reinterpret_cast<unsigned long long>(&y);
    return ((both | reinterpret_cast<unsigned long long>(&p)) & 15) == 0 ? 42 : 0;
}
