/* cf-test
purpose = "Type indices compare and hash equal for equivalent type_info objects."
clauses = ["type.index"]
mode = "run"
result = 42
*/
#include <typeindex>
int main() {
    std::type_index a(typeid(int)), b(typeid(const int)), c(typeid(char));
    return a == b && a != c && a.hash_code() == b.hash_code() ? 42 : 1;
}
