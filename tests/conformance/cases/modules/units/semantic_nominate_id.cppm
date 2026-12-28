export module semantic_nominate_id;
namespace A {
inline int pick(int) { return 0; }
} // namespace A
namespace B {
template<class T> int pick(T) { return 42; }
} // namespace B
using namespace A;
using namespace B;
export template<class T> int run(T x) { return pick<T>(x); }
