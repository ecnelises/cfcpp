export module semantic_nominate_alias;
namespace A {
inline int pick(long) { return 1; }
} // namespace A
namespace B {
inline int pick(int) { return 42; }
} // namespace B
namespace API {
using namespace A;
using namespace B;
} // namespace API
namespace Z = API;
export template<class T> int run(T x) { return Z::pick(x); }
