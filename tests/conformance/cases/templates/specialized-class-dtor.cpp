/* cf-test
purpose = "Define and invoke a destructor of an explicitly specialized class through its qualified name."
clauses = ["temp.expl.spec", "class.dtor"]
mode = "run"
result = 42
*/
int result;
namespace lib {
template<class> struct Owner;
template<> struct Owner<long> { int n; ~Owner(); };
Owner<long>::~Owner() { result = n; }
}
int main() { { lib::Owner<long> v{42}; } return result; }
