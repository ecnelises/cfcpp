export module semantic_adl_over;
inline int pick(int) { return 0; }
namespace API {
inline int pick(long) { return 0; }
export template<class T> int run(T x) { return pick(x); }
} // namespace API
