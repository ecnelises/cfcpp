export module semantic_nominate_nested;
namespace A {
inline int pick(long) { return 1; }
} // namespace A
namespace B {
inline int pick(int) { return 42; }
} // namespace B
namespace C {
using namespace A;
using namespace B;
} // namespace C
using namespace C;
export template<class T> int run(T x) { return pick(x); }
