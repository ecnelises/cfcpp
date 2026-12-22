/* cf-test
purpose = "A direct template base can be initialized by its qualified template-id, injected class name or an equivalent alias."
clauses = ["class.base.init","temp.class"]
mode = "run"
result = 42
*/
namespace ns {
template<class T> struct Base {
    T v;
    explicit Base(T x) : v(x) {}
};
}
struct Left : ns::Base<int> { Left() : ns::Base<int>(10) {} };
struct Right : ns::Base<int> { Right() : Base(20) {} };
using Part = ns::Base<int>;
struct Third : Part { Third() : Part(12) {} };
int main() { return Left{}.v + Right{}.v + Third{}.v; }
