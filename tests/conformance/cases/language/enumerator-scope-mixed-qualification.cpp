/* cf-test
purpose = "Combine unqualified, namespace and enum qualification in one definition."
clauses = ["dcl.enum"]
mode = "run"
result = 42
*/
namespace M {
enum Flags : unsigned { A = 40, B = A + 1, C = M::B + 1, D = M::Flags::C };
}
int main() { return M::D; }
