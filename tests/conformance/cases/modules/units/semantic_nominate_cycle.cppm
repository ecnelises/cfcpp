export module semantic_nominate_cycle;
namespace A {
inline int pick(long) { return 1; }
} // namespace A
namespace B {
inline int pick(int) { return 42; }
} // namespace B
namespace C {}
namespace D {
using namespace C;
using namespace A;
} // namespace D
namespace C {
using namespace D;
using namespace B;
} // namespace C
export template<class T> int run(T x) { return C::pick(x); }
