/* cf-test
purpose = "Resolve a static data member of a class template in class, field and variable alignment operands."
clauses = ["dcl.align", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct Shape { static constexpr int n = 8; };
struct alignas(Shape<int>::n) Block { char b; };
struct Container { char prefix; alignas(Shape<Block>::n * 2) char data; };
static_assert(alignof(Block) == 8 && alignof(Container) == 16);
static_assert(sizeof(Container) == 32);
int main() {
    alignas(Shape<long>::n) char buffer[1];
    return reinterpret_cast<unsigned long long>(buffer) % 8 == 0 ? 42 : 1;
}
