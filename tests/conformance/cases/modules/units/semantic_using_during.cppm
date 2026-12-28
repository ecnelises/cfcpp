export module semantic_using_during;
namespace D {
inline int pick(long) { return 42; }
} // namespace D
namespace API {
using D::pick;
}
namespace D {
inline int pick(int) { return 0; }
} // namespace D
namespace API {
export template<class U> int run(U x) { return pick(x); }
} // namespace API
