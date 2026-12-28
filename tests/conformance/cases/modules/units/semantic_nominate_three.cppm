export module semantic_nominate_three;
namespace A {
inline int pick(long) { return 1; }
} // namespace A
namespace B {
inline int pick(int) { return 42; }
} // namespace B
using namespace A;
using namespace B;
namespace C {
inline int pick(double) { return 0; }
} // namespace C
using namespace C;
export template<class T> int run(T x) { return pick(x); }
